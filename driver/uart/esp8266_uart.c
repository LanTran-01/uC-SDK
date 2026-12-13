/**
 * @file    esp8266_uart.c
 * @brief   ESP8266 direct-register UART0 & UART1 driver.
 * @details Implements `struct uc_uart_ops` from `include/uc/driver/uart.h`
 *          using the 80 MHz APB bus clock and 128-byte hardware TX/RX FIFOs,
 *          without depending on ESP8266 Mask ROM UART routines.
 */

#include "esp8266_uart.h"

#include <uc/arch/barrier.h>
#include <uc/driver/uart.h>
#include <uc/sys/errno.h>
#include <uc/sys/types.h>

#include "esp8266_iomux_regs.h"
#include "esp8266_soc.h"
#include "esp8266_uart_regs.h"

/** @brief Immutable per-instance hardware capabilities. */
struct esp8266_uart_hw_cfg {
    uint32_t uart_id; /**< Hardware index: 0 (UART0) or 1 (UART1). */
    bool     has_rx;  /**< True on UART0; false on UART1 (RX shares flash pins). */
};

static const struct esp8266_uart_hw_cfg s_uart0_cfg = {
    .uart_id = 0U,
    .has_rx  = true,
};

static const struct esp8266_uart_hw_cfg s_uart1_cfg = {
    .uart_id = 1U,
    .has_rx  = false,
};

/**
 * @brief   Configure IOMUX pads for UART0 (GPIO1/GPIO3) or UART1 (GPIO2 TX).
 * @param   id  UART hardware instance (0 or 1).
 */
static void esp8266_uart_config_pins(uint32_t id)
{
    if (id == 0U) {
        uint32_t tx = esp8266_reg_read(ESP8266_IOMUX_U0TXD);
        tx &= ~ESP8266_IOMUX_FUNC_MASK;
        tx |= ESP8266_IOMUX_FUNC(ESP8266_FUNC_U0TXD);
        esp8266_reg_write(ESP8266_IOMUX_U0TXD, tx);

        uint32_t rx = esp8266_reg_read(ESP8266_IOMUX_U0RXD);
        rx &= ~ESP8266_IOMUX_FUNC_MASK;
        rx |= ESP8266_IOMUX_FUNC(ESP8266_FUNC_U0RXD) | ESP8266_IOMUX_PULLUP;
        esp8266_reg_write(ESP8266_IOMUX_U0RXD, rx);
    } else {
        uint32_t tx = esp8266_reg_read(ESP8266_IOMUX_GPIO2);
        tx &= ~ESP8266_IOMUX_FUNC_MASK;
        tx |= ESP8266_IOMUX_FUNC(ESP8266_FUNC_U1TXD);
        esp8266_reg_write(ESP8266_IOMUX_GPIO2, tx);
    }
}

/** @brief Read current byte count queued in hardware TX FIFO. */
static uint32_t esp8266_uart_tx_fifo_count(uint32_t id)
{
    uint32_t status = esp8266_reg_read(ESP8266_UART_STATUS(id));
    return (status & ESP8266_UART_TXFIFO_CNT_MASK) >> ESP8266_UART_TXFIFO_CNT_SHIFT;
}

/** @brief Read current byte count waiting in hardware RX FIFO. */
static uint32_t esp8266_uart_rx_fifo_count(uint32_t id)
{
    return esp8266_reg_read(ESP8266_UART_STATUS(id)) & ESP8266_UART_RXFIFO_CNT_MASK;
}

/**
 * @brief   Initialize UART baud rate, framing, pin mux, and reset FIFOs.
 */
static uc_err_t esp8266_uart_hw_init(struct uc_device *dev,
                                     const struct uc_uart_config *cfg)
{
    uc_err_t rc = UC_OK;

    if ((dev == NULL) || (dev->cfg == NULL) || (cfg == NULL)) {
        rc = -UC_EINVAL;
    } else if ((cfg->baudrate == 0U) || (cfg->data_bits < 5U) ||
               (cfg->data_bits > 8U) ||
               ((cfg->stop_bits != 1U) && (cfg->stop_bits != 2U))) {
        rc = -UC_EINVAL;
    } else {
        const struct esp8266_uart_hw_cfg *hw =
            (const struct esp8266_uart_hw_cfg *)dev->cfg;
        uint32_t id = hw->uart_id;

        esp8266_uart_config_pins(id);

        /* Mask and clear all UART interrupts (polling baseline) */
        esp8266_reg_write(ESP8266_UART_INT_ENA(id), 0U);
        esp8266_reg_write(ESP8266_UART_INT_CLR(id), 0xFFFFFFFFUL);

        /* Compute rounded baudrate divider from 80 MHz APB bus clock */
        uint32_t div = (ESP8266_APB_CLK_HZ + (cfg->baudrate / 2U)) / cfg->baudrate;
        esp8266_reg_write(ESP8266_UART_CLKDIV(id), div & 0x000FFFFFUL);

        /* Encode frame format (data bits, stop bits, parity) */
        uint32_t conf0 = 0U;
        conf0 |= ((uint32_t)(cfg->data_bits - 5U) << ESP8266_UART_CONF0_BITS_SHIFT);
        conf0 |= (((cfg->stop_bits == 2U) ? 3UL : 1UL) << ESP8266_UART_CONF0_STOP_SHIFT);

        if (cfg->parity == UC_UART_PARITY_EVEN) {
            conf0 |= ESP8266_UART_CONF0_PARITY_EN;
        } else if (cfg->parity == UC_UART_PARITY_ODD) {
            conf0 |= ESP8266_UART_CONF0_PARITY_EN | ESP8266_UART_CONF0_PARITY;
        } else {
            /* UC_UART_PARITY_NONE: leave parity bits cleared */
        }

        /* Pulse FIFO reset bits to discard stale Mask ROM boot traffic */
        esp8266_reg_write(ESP8266_UART_CONF0(id),
                          conf0 | ESP8266_UART_CONF0_TXFIFO_RST | ESP8266_UART_CONF0_RXFIFO_RST);
        uc_arch_mem_barrier();
        esp8266_reg_write(ESP8266_UART_CONF0(id), conf0);
        uc_arch_mem_barrier();

        dev->initialized = true;
    }

    return rc;
}

/**
 * @brief   Mask interrupts and mark UART device uninitialized.
 */
static uc_err_t esp8266_uart_hw_deinit(struct uc_device *dev)
{
    uc_err_t rc = UC_OK;

    if ((dev == NULL) || (dev->cfg == NULL)) {
        rc = -UC_EINVAL;
    } else {
        const struct esp8266_uart_hw_cfg *hw =
            (const struct esp8266_uart_hw_cfg *)dev->cfg;

        esp8266_reg_write(ESP8266_UART_INT_ENA(hw->uart_id), 0U);
        esp8266_reg_write(ESP8266_UART_INT_CLR(hw->uart_id), 0xFFFFFFFFUL);
        dev->initialized = false;
    }

    return rc;
}

/**
 * @brief   Write one byte into the hardware TX FIFO (polling until space exists).
 */
static uc_err_t esp8266_uart_hw_putc(struct uc_device *dev, uint8_t ch)
{
    uc_err_t rc = UC_OK;

    if ((dev == NULL) || (dev->cfg == NULL)) {
        rc = -UC_EINVAL;
    } else {
        const struct esp8266_uart_hw_cfg *hw =
            (const struct esp8266_uart_hw_cfg *)dev->cfg;
        uint32_t id = hw->uart_id;

        while (esp8266_uart_tx_fifo_count(id) >= (ESP8266_UART_FIFO_LEN - 2U)) {
            /* Wait for headroom in 128-byte hardware TX FIFO */
        }

        esp8266_reg_write(ESP8266_UART_FIFO(id), (uint32_t)ch);
    }

    return rc;
}

/**
 * @brief   Read one byte from the hardware RX FIFO if available (non-blocking).
 */
static uc_err_t esp8266_uart_hw_getc(struct uc_device *dev, uint8_t *out_ch)
{
    uc_err_t rc = UC_OK;

    if ((dev == NULL) || (dev->cfg == NULL) || (out_ch == NULL)) {
        rc = -UC_EINVAL;
    } else {
        const struct esp8266_uart_hw_cfg *hw =
            (const struct esp8266_uart_hw_cfg *)dev->cfg;

        if (!hw->has_rx) {
            rc = -UC_ENOSYS;
        } else if (esp8266_uart_rx_fifo_count(hw->uart_id) == 0U) {
            rc = -UC_EAGAIN;
        } else {
            uint32_t raw = esp8266_reg_read(ESP8266_UART_FIFO(hw->uart_id));
            *out_ch = (uint8_t)(raw & 0xFFU);
        }
    }

    return rc;
}

/**
 * @brief   Wait until all queued bytes leave the hardware TX FIFO.
 */
static uc_err_t esp8266_uart_hw_flush(struct uc_device *dev)
{
    uc_err_t rc = UC_OK;

    if ((dev == NULL) || (dev->cfg == NULL)) {
        rc = -UC_EINVAL;
    } else {
        const struct esp8266_uart_hw_cfg *hw =
            (const struct esp8266_uart_hw_cfg *)dev->cfg;

        while (esp8266_uart_tx_fifo_count(hw->uart_id) != 0U) {
            /* Drain TX hardware FIFO */
        }
    }

    return rc;
}

static const struct uc_uart_ops s_esp8266_uart_ops = {
    .init   = esp8266_uart_hw_init,
    .deinit = esp8266_uart_hw_deinit,
    .putc   = esp8266_uart_hw_putc,
    .getc   = esp8266_uart_hw_getc,
    .flush  = esp8266_uart_hw_flush,
};

static struct uc_device s_esp8266_uart0_dev = {
    .name        = "uart0",
    .ops         = &s_esp8266_uart_ops,
    .cfg         = &s_uart0_cfg,
    .priv        = NULL,
    .initialized = false,
};

static struct uc_device s_esp8266_uart1_dev = {
    .name        = "uart1",
    .ops         = &s_esp8266_uart_ops,
    .cfg         = &s_uart1_cfg,
    .priv        = NULL,
    .initialized = false,
};

struct uc_device *esp8266_uart_device(uint32_t uart_id)
{
    struct uc_device *dev = NULL;

    if (uart_id == 0U) {
        dev = &s_esp8266_uart0_dev;
    } else if (uart_id == 1U) {
        dev = &s_esp8266_uart1_dev;
    } else {
        dev = NULL;
    }

    return dev;
}

uc_err_t esp8266_uart_driver_init(void)
{
    uc_err_t rc = uc_device_register(&s_esp8266_uart0_dev);
    if ((rc == UC_OK) || (rc == -UC_EBUSY)) {
        rc = uc_device_register(&s_esp8266_uart1_dev);
        if (rc == -UC_EBUSY) {
            rc = UC_OK;
        }
    }

    return rc;
}
