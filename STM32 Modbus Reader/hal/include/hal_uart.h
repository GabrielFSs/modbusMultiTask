#ifndef _HAL_UART_H_

typedef struct hal_uart_drv_s * hal_uart_drv_t;

typedef enum
{
    HAL_UART_DEV_1,
    HAL_UART_DEV_2,
    HAL_UART_DEVS_N
} hal_uart_dev_interface_t;

typedef enum
{ 
    HAL_UART_BAUD_9600 = 9600,
    HAL_UART_BAUD_19200 = 19200,
    HAL_UART_BAUD_38400 = 38400,
    HAL_UART_BAUD_57600 = 57600,
    HAL_UART_BAUD_115200 = 115200,
    HAL_UART_BAUD_230400 = 230400
} hal_uart_baud_t;


typedef enum
{
    HAL_UART_STOPBIT_1 = 1,
    HAL_UART_STOPBIT_1_5,
    HAL_UART_STOPBIT_2
} hal_uart_dev_stopbit_t;

typedef enum
{
    HAL_UART_PARITY_NONE = 0,
    HAL_UART_PARITY_EVEN,
    HAL_UART_PARITY_ODD
} hal_uart_dev_parity_t;

typedef enum
{
    UART_DIR_NONE,
    UART_DIR_GPIO
} uart_dir_ctrl_t;

typedef enum
{
    UART_MODE_POLLING,
    UART_MODE_INTERRUPT,
    UART_MODE_DMA
} uart_mode_t;

typedef enum
{
    UART_DUPLEX_FULL,
    UART_DUPLEX_HALF
} uart_duplex_t;

typedef enum
{
    UART_STATUS_OK,          
    UART_STATUS_TIMEOUT,     
    UART_STATUS_BUFFER_FULL, 
    UART_STATUS_ERROR,       
    UART_STATUS_ABORTED   
} uart_status_t;

typedef enum
{
    UART_EVENT_RX_DONE,
    UART_EVENT_TX_DONE
} uart_event_t;

typedef struct 
{
    hal_uart_baud_t  baudrate;
    hal_uart_dev_stopbit_t  stopbits;
    hal_uart_dev_parity_t  parity;
    uint8_t  *rx_buffer;
    uint16_t  rx_buffer_size;
    uint8_t  *tx_buffer;
    uint16_t  tx_buffer_size;   
    uart_dir_ctrl_t comm_control;
    uart_mode_t comm_mode;
    uart_duplex_t duplex_mode;
} hal_uart_cfg_t;

typedef void (*hal_uart_event_cb_t)(hal_uart_drv_t  dev, uart_event_t event, uart_status_t  status, const uint8_t  *data, size_t len, void *ctx);

void hal_uart_set_event_cb(hal_uart_drv_t dev, hal_uart_event_cb_t cb, void *ctx);

typedef struct hal_uart_drv_imp_s
{
    void (*init)(void);
    void (*deinit)(void);

    hal_uart_drv_t (*open)(hal_uart_dev_interface_t interface, const hal_uart_cfg_t *cfg);
    void (*close)(hal_uart_drv_t dev);

    uart_status_t (*write)(hal_uart_drv_t dev, const uint8_t *data, size_t len, size_t *written, uint32_t timeout_ms);
    uart_status_t (*read)(hal_uart_drv_t dev, uint8_t *data, size_t maxlen, size_t *read, uint32_t timeout_ms);

    void (*flush)(hal_uart_drv_t dev);

    void (*set_event_cb)(hal_uart_drv_t dev, hal_uart_event_cb_t cb, void *ctx);

} hal_uart_drv_imp_t;


#endif /* _HAL_UART_H_ */