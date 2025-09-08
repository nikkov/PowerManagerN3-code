typedef enum command_e {LED_OFF, LED_ON, LED_FAST_BLINK, LED_SLOW_BLINK} command_t;
typedef enum state_pdu {PDU_IDLE, PDU_RECEIVE} state_pdu_t;
typedef enum state_programm { ST_EXIT, ST_PROG_WAIT, ST_PROG } state_programm_t;

typedef enum state_main { ST_STANDBY, ST_POWER_ON, ST_WAIT_LOAD, ST_WORKING, ST_POWER_OFF, ST_WAIT_SHUTDOWN, ST_SHUTDOWN } state_main_t;

typedef enum button_code { CODE_NONE, CODE_PRESS, CODE_LONG } button_code_t;

typedef struct state_flag_struct {
  uint8_t cmd_receive_ok : 1;
  uint8_t cmd_repeat : 1;
  uint8_t led_flag : 1;
} state_flag_t;
