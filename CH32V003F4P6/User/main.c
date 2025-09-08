#include "debug.h"
#include "types.h"
#include "pins.h"

/* §Ó§à§Ý§ê§Ö§Ò§ß§í§Ö §Ü§à§ß§ã§ä§Ñ§ß§ä§í, §à§á§â§Ö§Õ§Ö§Ý§Ö§ß§ß§í§Ö §à§á§í§ä§ß§í§Þ §á§å§ä§Ö§Þ */
#define START_IMP_TH    (uint8_t)25
#define START_IMP_MAX   (uint8_t)30
#define REPEAT_IMP_MIN  (uint8_t)16
#define BIT_IMP_MAX     (uint8_t)6
#define BIT_IMP_TH      (uint8_t)3
#define NUM_REPEAT_MIN  24

#define MAX_SIZE    4
#define PACK_ADR    0
#define PACK_COM    2


void init_power_en_out() {
  GPIO_InitTypeDef GPIO_InitStructure = {0};
  GPIO_InitStructure.GPIO_Pin = POWER_EN_OUTPUT_PIN;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; // §¯§à§Ø§Ü§Ñ §Ü§à§ß§æ§Ú§Ô§å§â§Ú§â§å§Ö§ä§ã§ñ §ß§Ñ §Ó§í§Ó§à§Õ, Push-pull mode
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz; // 2 MHz output speed
  GPIO_Init(POWER_EN_OUTPUT_PORT, &GPIO_InitStructure);
}
void init_power_off_in() {
  GPIO_InitTypeDef GPIO_InitStructure = {0};
  EXTI_InitTypeDef EXTI_InitStructure = {0};
  GPIO_InitStructure.GPIO_Pin = POWER_OFF_INPUT_PIN;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; // §¯§à§Ø§Ü§Ñ §Ü§à§ß§æ§Ú§Ô§å§â§Ú§â§å§Ö§ä§ã§ñ §ß§Ñ §Ó§Ó§à§Õ, §Ó§í§ç§à§Õ §ã §á§à§Õ§ä§ñ§Ø§Ü§à§Û
  GPIO_Init(POWER_OFF_INPUT_PORT, &GPIO_InitStructure);

  // §±§â§Ö§â§í§Ó§Ñ§ß§Ú§Ö §Ó§Ü§Ý§ð§é§Ö§ß§à, §á§à Falling edge only
  GPIO_EXTILineConfig(GPIO_PortSourceGPIOD, GPIO_PinSource5);
  EXTI_InitStructure.EXTI_Line = EXTI_Line5;
  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling;//EXTI_Trigger_Falling;
  EXTI_InitStructure.EXTI_LineCmd = ENABLE;
  EXTI_Init(&EXTI_InitStructure);
}
void init_relay_on_out() {
  GPIO_InitTypeDef GPIO_InitStructure = {0};
  GPIO_InitStructure.GPIO_Pin = POWER_RELAY_OUTPUT_PIN;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; // §¯§à§Ø§Ü§Ñ §Ü§à§ß§æ§Ú§Ô§å§â§Ú§â§å§Ö§ä§ã§ñ §ß§Ñ §Ó§í§Ó§à§Õ, Push-pull mode
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz; // 2 MHz output speed
  GPIO_Init(POWER_RELAY_OUTPUT_PORT, &GPIO_InitStructure);
}
void init_ir_in() {
  GPIO_InitTypeDef GPIO_InitStructure = {0};
  EXTI_InitTypeDef EXTI_InitStructure = {0};
  GPIO_InitStructure.GPIO_Pin = PDU_INPUT_PIN;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; // §¯§à§Ø§Ü§Ñ §Ü§à§ß§æ§Ú§Ô§å§â§Ú§â§å§Ö§ä§ã§ñ §ß§Ñ §Ó§Ó§à§Õ, §Ó§í§ç§à§Õ §ã §á§à§Õ§ä§ñ§Ø§Ü§à§Û
  GPIO_Init(PDU_INPUT_PORT, &GPIO_InitStructure);

  // §±§â§Ö§â§í§Ó§Ñ§ß§Ú§Ö §Ó§Ü§Ý§ð§é§Ö§ß§à, §á§à Falling edge only
  GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource3);
  EXTI_InitStructure.EXTI_Line = EXTI_Line3;
  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
  EXTI_InitStructure.EXTI_LineCmd = ENABLE;
  EXTI_Init(&EXTI_InitStructure);
}
void init_led_out() {
  GPIO_InitTypeDef GPIO_InitStructure = {0};
  GPIO_InitStructure.GPIO_Pin = LED_OUTPUT_PIN;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; // §¯§à§Ø§Ü§Ñ §Ü§à§ß§æ§Ú§Ô§å§â§Ú§â§å§Ö§ä§ã§ñ §ß§Ñ §Ó§í§Ó§à§Õ, Push-pull mode
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz; // 2 MHz output speed
  GPIO_Init(LED_OUTPUT_PORT, &GPIO_InitStructure);
  GPIO_WriteBit(LED_OUTPUT_PORT, LED_OUTPUT_PIN, LED_OFF_VALUE);
}
void init_button_in() {
  GPIO_InitTypeDef GPIO_InitStructure = {0};
  EXTI_InitTypeDef EXTI_InitStructure = {0};
  GPIO_InitStructure.GPIO_Pin = BUTTON_INPUT_PIN;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; // §¯§à§Ø§Ü§Ñ §Ü§à§ß§æ§Ú§Ô§å§â§Ú§â§å§Ö§ä§ã§ñ §ß§Ñ §Ó§Ó§à§Õ, §Ó§í§ç§à§Õ §ã §á§à§Õ§ä§ñ§Ø§Ü§à§Û
  GPIO_Init(BUTTON_INPUT_PORT, &GPIO_InitStructure);

  // §±§â§Ö§â§í§Ó§Ñ§ß§Ú§Ö §Ó§Ü§Ý§ð§é§Ö§ß§à, §á§à Falling edge only
  GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource2);
  EXTI_InitStructure.EXTI_Line = EXTI_Line2;
  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
  EXTI_InitStructure.EXTI_LineCmd = ENABLE;
  EXTI_Init(&EXTI_InitStructure);
}

/* §Ù§Ñ§á§å§ã§Ü §ä§Ñ§Û§Þ§Ö§â§Ñ */
void start_timer() {
    TIM_Cmd(TIM2, ENABLE);
}

/* §à§ã§ä§Ñ§ß§à§Ó§Ü§Ñ §ä§Ñ§Û§Þ§Ö§â§Ñ §á§Ö§â§Ö§Õ §Ù§Ñ§ã§í§á§Ñ§ß§Ú§Ö§Þ */
void stop_timer() {
    TIM_Cmd(TIM2, DISABLE);
}

/* §Ú§ß§Ú§è§Ú§Ñ§Ý§Ú§Ù§Ñ§è§Ú§ñ §ä§Ñ§Û§Þ§Ö§â§Ñ */
void TIM2_init(u16 autoreload, u16 prescaler)
{
    TIM_TimeBaseInitTypeDef TIMBase_InitStruct;
    NVIC_InitTypeDef NVIC_InitStruct;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    TIMBase_InitStruct.TIM_Period = autoreload;
    TIMBase_InitStruct.TIM_CounterMode = TIM_CounterMode_Up;
    TIMBase_InitStruct.TIM_Prescaler = prescaler;
    TIMBase_InitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInit(TIM2, &TIMBase_InitStruct);

    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);

    NVIC_InitStruct.NVIC_IRQChannel = TIM2_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 5;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 5;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);
    TIM_Cmd(TIM2, ENABLE);
}

void init(void)
{
    NVIC_InitTypeDef NVIC_InitStructure = {0};

    SystemCoreClockUpdate();
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
    RCC_APB2PeriphClockCmd(RCC_APB1Periph_TIM2 | RCC_APB2Periph_AFIO | RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD, ENABLE);
    Delay_Init();
    init_power_en_out();
    init_power_off_in();
    init_relay_on_out();
    init_ir_in();
    init_led_out();
    init_button_in();
    TIM2_init(256-1, 12000-1);

    NVIC_InitStructure.NVIC_IRQChannel = EXTI7_0_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

static volatile state_flag_t stateFlag;
static state_pdu_t curState = PDU_IDLE;

volatile uint8_t packet[MAX_SIZE];
volatile uint8_t  packetRepeat;

volatile uint8_t overflowTimerCounter = 0;
volatile uint8_t currentTimerValue = 0;

void PDU_Handler(void) {
  static uint8_t prevCounter = 0;
  static uint8_t currentCounter = 0;
  static uint8_t data = 0;
  static uint8_t countBit = 0;
  static uint8_t countByte = 0;
  uint8_t countersDiff;

  prevCounter = currentCounter;
  currentCounter = currentTimerValue;

  if (currentCounter > prevCounter)
    countersDiff = currentCounter - prevCounter;
  else
    countersDiff = currentCounter + (255 - prevCounter);

  switch(curState)
  {
  case PDU_IDLE:
    if (countersDiff < START_IMP_MAX) {
      if (countersDiff > START_IMP_TH) {
        data = 0;
        countBit = 0;
        countByte = 0;
        packetRepeat = 0;
        curState = PDU_RECEIVE;
      }
      else {
        if(countersDiff > REPEAT_IMP_MIN) {
          stateFlag.cmd_repeat = 1;
          packetRepeat++;
        }
      }
    }
    break;
  case PDU_RECEIVE:
    if (countersDiff < BIT_IMP_MAX) {
      if (countersDiff > BIT_IMP_TH) {
        data |=  0x80;
      }
      countBit++;
      if (countBit == 8) {
        packet[countByte] = data;
        countBit = 0;
        data = 0;
        countByte++;
        if (countByte >= MAX_SIZE) {
          /* §ã§â§Ñ§Ó§ß§Ö§ß§Ú§Ö §á§â§ñ§Þ§à§Ô§à §Ú §Ú§ß§Ó§Ö§â§ä§Ú§â§à§Ó§Ñ§ß§ß§à§Ô§à §Ò§Ý§à§Ü§Ñ */
          if((packet[0] ^ packet[1]) == 0xFF &&
            (packet[2] ^ packet[3]) == 0xFF) {
              stateFlag.cmd_receive_ok = 1;
          }
          else
              stateFlag.cmd_receive_ok = 0;
          //stateFlag.cmd_receive_ok = 1;
          curState = PDU_IDLE;
          break;
        }
      }
      data = data >> 1;
    }
    else {
      packetRepeat = 0;
      curState = PDU_IDLE;
    }
    break;

  default:
    break;
  }
}

/* §±§à§Ý§å§é§Ö§ß§Ú§Ö §á§à§ã§Ý§Ö§Õ§ß§Ö§Û, §á§â§Ú§ß§ñ§ä§à§Û §à§ä §±§¥§µ §Ü§à§Þ§Ñ§ß§Õ§í §Ú§Ý§Ú 0 */
uint8_t PDU_GetCom(void) {
  if (stateFlag.cmd_receive_ok) {
    stateFlag.cmd_receive_ok = 0;
    return packet[PACK_COM];
  }
  return 0;
}

/* §±§à§Ý§å§é§Ö§ß§Ú§Ö §Ü§à§Ý§Ú§é§Ö§ã§ä§Ó§Ñ §á§à§Ó§ä§à§â§à§Ó §á§à§ã§Ý§Ö§Õ§ß§Ö§Û, §á§â§Ú§ß§ñ§ä§à§Û §à§ä §±§¥§µ §Ü§à§Þ§Ñ§ß§Õ§í */
uint8_t PDU_GetNumRepeat(void) {
  if (stateFlag.cmd_repeat) {
    stateFlag.cmd_repeat = 0;
    return packetRepeat;
  }
  return 0;
}

/* §Þ§à§â§Ô§Ñ§Ö§ä §ã§Ó§Ö§ä§à§Õ§Ú§à§Õ§à§Þ §Ú§Ý§Ú §Ô§Ñ§ã§Ú§ä §Ö§Ô§à */
uint8_t PDU_Led(command_t com)
{
  static uint8_t count = 0;
  static uint8_t period = 0;

  switch(com)
  {
  case LED_FAST_BLINK:
    {
      if (stateFlag.led_flag) {
        stateFlag.led_flag = 0;
        GPIO_WriteBit(LED_OUTPUT_PORT, LED_OUTPUT_PIN, GPIO_ReadOutputDataBit(LED_OUTPUT_PORT, LED_OUTPUT_PIN) ^ 1);
        ++count;
      }
    }
    break;
  case LED_SLOW_BLINK:
    {
      if (stateFlag.led_flag) {
        stateFlag.led_flag = 0;
        ++period;
        if(period == 6) {
          period = 0;
          GPIO_WriteBit(LED_OUTPUT_PORT, LED_OUTPUT_PIN, GPIO_ReadOutputDataBit(LED_OUTPUT_PORT, LED_OUTPUT_PIN) ^ 1);
        }
        ++count;
      }
    }
    break;
  case LED_ON: {
      GPIO_WriteBit(LED_OUTPUT_PORT, LED_OUTPUT_PIN, LED_ON_VALUE);
    }
    break;
  case LED_OFF: {
      GPIO_WriteBit(LED_OUTPUT_PORT, LED_OUTPUT_PIN,  LED_OFF_VALUE);
      count = 0;
    }
    break;
  }
  return count;
}

/* §±§Ö§â§Ö§ç§à§Õ §Ó §â§Ö§Ø§Ú§Þ §ã§ß§Ñ */
void sleep() {
  stop_timer();
  __WFI();
  start_timer();
}

/* §ã§à§ç§â§Ñ§ß§Ö§ß§ß§í§Û §Ó EEPROM §Ü§à§Õ §Ü§à§Þ§Ñ§ß§Õ§í §Ó§Ü§Ý§ð§é§Ö§ß§Ú§ñ §à§ä §á§å§Ý§î§ä§Ñ §¥§µ*/
uint8_t stored_command;

#define PAGE_WRITE_START_ADDR          ((uint32_t)0x08003000) /* Start from 12K */
#define PAGE_WRITE_END_ADDR            ((uint32_t)0x08004000) /* End at 16K */
#define FLASH_PAGE_SIZE                1024

uint8_t read_command_from_flash()
{
    u8  i = 8;
    uint8_t ret_value = 0;
    for(i = 0; i <= 255; i++){
        u32 data = *(u32 *)(0x08003000 + 4 * i);
        if(data == 0xFFFFFFFF)
            break;
        ret_value = data;
    }
    return ret_value;
}

/* §ã§à§ç§â§Ñ§ß§Ö§ß§ß§í§Û §Ó FLASH §Ü§à§Õ §Ü§à§Þ§Ñ§ß§Õ§í §Ó§Ü§Ý§ð§é§Ö§ß§Ú§ñ §à§ä §á§å§Ý§î§ä§Ñ §¥§µ*/
void write_command_to_flash(uint8_t cmd)
{
    /* §ß§Ñ§ç§à§Õ§Ú§Þ §á§Ö§â§Ó§å§ð §ã§Ó§à§Ò§à§Õ§ß§å§ð §ñ§é§Ö§Û§Ü§å */
    u32  i;
    u32 data = cmd;
    for(i = 0; i < 256; i++){
        u32 data = *(u32 *)(0x08003000 + 4 * i);
        if(data == 0xFFFFFFFF)
            break;
    }
    FLASH_Unlock();
    FLASH_ClearFlag(FLASH_FLAG_BSY | FLASH_FLAG_EOP | FLASH_FLAG_WRPRTERR);

    /* §Ó§ã§Ö §ñ§é§Ö§Û§Ü§Ú §Ù§Ñ§ß§ñ§ä§í */
    if(i == 256) {
        FLASH_ErasePage(PAGE_WRITE_START_ADDR);
        i = 0;
    }
    FLASH_ProgramWord(PAGE_WRITE_START_ADDR + 4 * i, data);
    FLASH_Lock();

    stored_command = *(u32 *)(0x08003000 + 4 * i);
}

/* §á§â§à§Ô§â§Ñ§Þ§Þ§Ú§â§à§Ó§Ñ§ß§Ú§Ö §Ü§ß§à§á§Ü§Ú §±§¥§µ */
void set_command() {
  state_programm_t state = ST_PROG_WAIT;
  uint8_t command_power;
  uint8_t data = 0;
  // §±§Ö§â§Ö§ç§à§Õ §Ó §â§Ö§Ø§Ú§Þ §á§â§à§Ô§â§Ñ§Þ§Þ§Ú§â§à§Ó§Ñ§ß§Ú§ñ
  state = ST_PROG_WAIT;
  while(state != ST_EXIT) {
    data = PDU_GetCom();
    switch(state)
    {
      // §á§â§à§Ó§Ö§â§ñ§Ö§Þ, §Õ§Ö§Û§ã§ä§Ó§Ú§ä§Ö§Ý§î§ß§à §Ý§Ú §á§à§Ý§î§Ù§à§Ó§Ñ§ä§Ö§Ý§î §ç§à§é§Ö§ä §á§à§á§Ñ§ã§ä§î §Ó §â§Ö§Ø§Ú§Þ §á§â§à§Ô§â§Ñ§Þ§Þ§Ú§â§à§Ó§Ñ§ß§Ú§ñ. §Ó §ï§ä§à§Þ §â§Ö§Ø§Ú§Þ§Ö §Ü§ß§à§á§Ü§Ú §ß§Ö §Õ§à§Ý§Ø§ß§í §ß§Ñ§Ø§Ú§Þ§Ñ§ä§î§ã§ñ
    case ST_PROG_WAIT:
      if (data != 0) {
        PDU_Led(LED_OFF);
        state = ST_EXIT;
      }
      else
        // §Ö§ã§Ý§Ú §Ü§ß§à§á§Ü§Ú §ß§Ö §ß§Ñ§Ø§Ú§Þ§Ñ§Ý§Ú§ã§î §á§à§Ü§Ñ §Þ§Ú§Ô§Ñ§Ý §ã§Ó§Ö§ä§à§Õ§Ú§à§Õ, §ä§à §à§ä§Ü§Ý§ð§é§Ñ§Ö§Þ §Ó§í§ç§à§Õ§í §Ú §á§Ö§â§Ö§ç§à§Õ§Ú§Þ §Ó §â§Ö§Ø§Ú§Þ §á§â§à§Ô§â§Ñ§Þ§Þ§Ú§â§à§Ó§Ñ§ß§Ú§ñ
        if (PDU_Led(LED_FAST_BLINK) > NUM_REPEAT_MIN) {
          PDU_Led(LED_ON);
          state = ST_PROG;
        }
      break;

      // §Ù§Ñ§á§Ú§ê§Ö§Þ §Ü§à§Õ §Ü§à§Þ§Ñ§ß§Õ§í
    case ST_PROG:
      if (data != 0) {
        command_power = data;
        // §ã§à§ç§â§Ñ§ß§Ö§ß§Ú§Ö §ß§à§Ó§à§Ô§à §Ü§à§Õ§Ñ §Ü§à§Þ§Ñ§ß§Õ§í §Ó§Ü§Ý§ð§é§Ö§ß§Ú§ñ §Ó EEPROM
        if(stored_command != command_power) {
            write_command_to_flash(command_power);
        }
        PDU_Led(LED_OFF);
        state = ST_EXIT;
      }
      else
        GPIO_WriteBit(POWER_EN_OUTPUT_PORT, POWER_EN_OUTPUT_PIN, GPIO_ReadOutputDataBit(POWER_EN_OUTPUT_PORT, POWER_EN_OUTPUT_PIN) ^ 1);
      break;

    default:
      state = ST_EXIT;
      break;
    }
  }
}

int main(void)
{
    uint8_t cmd = 0;

    uint8_t current_time = 0;
    uint8_t period = 0;

    uint8_t current_sost_button = 0;
    uint8_t prev_sost_button = 0;
    uint8_t time_press_button = 0;

    uint8_t time_prev_timeout = 0;
    uint16_t timeout = 0;

    uint8_t time_sleep_enable = 0;
    uint8_t sleep_enable = 0;

    button_code_t button_sost = CODE_NONE;
    state_main_t state = ST_STANDBY;

    uint8_t command_power;

    stateFlag.cmd_receive_ok  = 0;
    stateFlag.cmd_repeat  = 0;
    stateFlag.led_flag = 0;

    init();
    stored_command = read_command_from_flash();

    /* §¦§ã§Ý§Ú §á§â§Ú §Ó§Ü§Ý§ð§é§Ö§ß§Ú§Ú §Ü§ß§à§á§Ü§Ñ §á§Ú§ä§Ñ§ß§Ú§ñ §Ù§Ñ§Ø§Ñ§ä§Ñ, §ä§à §á§Ö§â§Ö§ç§à§Õ§Ú§Þ §Ó §â§Ö§Ø§Ú§Þ §á§â§à§Ô§â§Ñ§Þ§Þ§Ú§â§à§Ó§Ñ§ß§Ú§ñ §Ü§ß§à§á§Ü§Ú §¥§µ */
    if(GPIO_ReadInputDataBit(BUTTON_INPUT_PORT, BUTTON_INPUT_PIN) == 0)
      set_command();

    // §¹§Ú§ä§Ñ§Ö§Þ §Ü§à§Õ §Ü§à§Þ§Ñ§ß§Õ§í §±§¥§µ §Ú§Ù EEPROM
    command_power = stored_command;

    // §å§ã§ä§Ñ§ß§à§Ó§Ú§Þ shutdown §Ó §ß§Ö§Ñ§Ü§ä§Ú§Ó§ß§à§Ö §ã§à§ã§ä§à§ñ§ß§Ú§Ö
    GPIO_WriteBit(POWER_EN_OUTPUT_PORT, POWER_EN_OUTPUT_PIN, POWER_EN_OUTPUT_NO_VALUE);

    // §â§Ñ§Ò§à§é§Ú§Û §è§Ú§Ü§Ý
    while(1) {
      button_sost = CODE_NONE;
      if(GPIO_ReadInputDataBit(BUTTON_INPUT_PORT, BUTTON_INPUT_PIN) == 0) { // §¬§ß§à§á§Ü§Ñ §ß§Ñ§Ø§Ñ§ä§Ñ
        sleep_enable = 0;
        if(current_sost_button == 0) {
          // §ã§Þ§Ö§ß§Ñ §ã§à§ã§ä§à§ñ§ß§Ú§ñ
          current_sost_button = 1;
          time_press_button = overflowTimerCounter;
        }
        else
        {
          // §Ü§ß§à§á§Ü§Ñ §Ó§ã§Ö §Ö§ë§Ö §ß§Ñ§Ø§Ñ§ä§Ñ
          current_time = overflowTimerCounter;
          if (current_time  >= time_press_button)
            period = current_time - time_press_button;
          else
            period = current_time + (255 - time_press_button);

          if(period > 38)
            button_sost = CODE_LONG;
          else
            if(period > 0) {
              if(prev_sost_button == 0) {
                prev_sost_button = 1;
                button_sost = CODE_PRESS;
              }
            }
        }
      }
      else
      {
        prev_sost_button = 0;
        current_sost_button = 0;
        cmd = PDU_GetCom();
        if(cmd != 0 && cmd == command_power) {
          button_sost = CODE_PRESS;
          sleep_enable = 0;
        }
        else
          sleep_enable = 1;
      }

      switch(state) {
      case ST_STANDBY:
        if(button_sost == CODE_PRESS) // §ß§Ñ§Ø§Ñ§ä§Ñ §Ü§ß§à§á§Ü§Ñ §Ú§Ý§Ú §á§à§Ý§å§é§Ö§ß§Ñ §Ü§à§Þ§Ñ§ß§Õ§Ñ §à§ä §±§¥§µ
          state = ST_POWER_ON;
        break;
      case ST_POWER_ON:
        // §Ó§Ü§Ý§ð§é§Ú§Þ §â§Ö§Ý§Ö
        GPIO_WriteBit(POWER_RELAY_OUTPUT_PORT, POWER_RELAY_OUTPUT_PIN, 1);

        state = ST_WAIT_LOAD;
        sleep_enable = 0;
        timeout = 0;
        time_prev_timeout = overflowTimerCounter;
        break;
      case ST_WAIT_LOAD:
        if(GPIO_ReadInputDataBit(POWER_OFF_INPUT_PORT, POWER_OFF_INPUT_PIN) == POWER_OFF_INPUT_ON_VALUE) {
          PDU_Led(LED_ON);
          state = ST_WORKING;
        }
        else {
          if(button_sost == CODE_LONG)
            state = ST_SHUTDOWN;
          else {
            current_time = overflowTimerCounter;
            if (current_time  >= time_prev_timeout)
              period = current_time - time_prev_timeout;
            else
              period = current_time + (255 - time_prev_timeout);

            time_prev_timeout = overflowTimerCounter;
            timeout += period;
            // §¦§ã§Ý§Ú §Ù§Ñ 2 §Þ§Ú§ß§å§ä§í §ß§Ö §Õ§à§Ø§Õ§Ñ§Ý§Ú§ã§î §á§à§Õ§ä§Ó§Ö§â§Ø§Õ§Ö§ß§Ú§ñ §Ù§Ñ§Ô§â§å§Ù§Ü§Ú, §ä§à §à§ä§Ü§Ý§ð§é§Ñ§Ö§Þ §á§Ú§ä§Ñ§ß§Ú§Ö
            if(timeout > 940) {
              state = ST_SHUTDOWN;
            }
            else
              PDU_Led(LED_SLOW_BLINK);
          }
        }
        sleep_enable = 0;
        break;
      case ST_WORKING:
        if(button_sost == CODE_PRESS) {               // §ß§Ñ§Ø§Ñ§ä§Ñ §Ü§ß§à§á§Ü§Ñ §à§ä§Ü§Ý§ð§é§Ö§ß§Ú§ñ
          state = ST_POWER_OFF;
        }
        if(GPIO_ReadInputDataBit(POWER_OFF_INPUT_PORT, POWER_OFF_INPUT_PIN) == POWER_OFF_INPUT_OFF_VALUE) { // §á§â§à§á§Ñ§Ý §ã§Ú§Ô§ß§Ñ§Ý POWER_OFF_INPUT_PIN, §ä.§Ö. §Õ§Ö§Ó§Ñ§Û§ã §Ó shutdown
          state = ST_SHUTDOWN;
        }
        break;
      case ST_POWER_OFF:
        // §Õ§Ñ§Õ§Ú§Þ §Ü§à§Þ§Ñ§ß§Õ§å §ß§Ñ shutdown §å§ã§ä§â§à§Û§ã§ä§Ó§å
        GPIO_WriteBit(POWER_EN_OUTPUT_PORT, POWER_EN_OUTPUT_PIN, POWER_EN_OUTPUT_SIGNAL_VALUE);
        Delay_Ms(300);

        // §Ó§Ü§Ý§ð§é§Ú§Þ §ã§Ó§Ö§ä§à§Õ§Ú§à§Õ §ß§Ñ §Þ§Ú§Ô§Ñ§ß§Ú§Ö §Õ§à §à§Ü§à§ß§é§Ñ§ß§Ú§ñ §Ù§Ñ§Ó§Ö§â§ê§Ö§ß§Ú§ñ §â§Ñ§Ò§à§ä§í §å§ã§ä§â§à§Û§ã§ä§Ó§Ñ
        state = ST_WAIT_SHUTDOWN;
        sleep_enable = 0;
        timeout = 0;
        time_prev_timeout = overflowTimerCounter;
        break;
      case ST_WAIT_SHUTDOWN:
        if(button_sost == CODE_LONG || GPIO_ReadInputDataBit(POWER_OFF_INPUT_PORT, POWER_OFF_INPUT_PIN) == POWER_OFF_INPUT_OFF_VALUE) {
          state = ST_SHUTDOWN;
        }
        else {
          current_time = overflowTimerCounter;
          if (current_time  >= time_prev_timeout)
            period = current_time - time_prev_timeout;
          else
            period = current_time + (255 - time_prev_timeout);
          time_prev_timeout = overflowTimerCounter;
          timeout += period;
          // §¦§ã§Ý§Ú §Ù§Ñ 2 §Þ§Ú§ß§å§ä§í §ß§Ö §Õ§à§Ø§Õ§Ñ§Ý§Ú§ã§î §á§à§Õ§ä§Ó§Ö§â§Ø§Õ§Ö§ß§Ú§ñ §à§ä§Ü§Ý§ð§é§Ö§ß§Ú§ñ, §ä§à §à§ä§Ü§Ý§ð§é§Ñ§Ö§Þ §á§Ú§ä§Ñ§ß§Ú§Ö
          if(timeout > 940) {
            state = ST_SHUTDOWN;
          }
          else
            PDU_Led(LED_SLOW_BLINK);
        }
        // §Ó§Ö§â§ß§Ö§Þ §ã§Ú§Ô§ß§Ñ§Ý §ß§Ñ shutdown §Ó §ß§Ö§Ñ§Ü§ä§Ú§Ó§ß§à§Ö §ã§à§ã§ä§à§ñ§ß§Ú§Ö
        GPIO_WriteBit(POWER_EN_OUTPUT_PORT, POWER_EN_OUTPUT_PIN, POWER_EN_OUTPUT_NO_VALUE);
        sleep_enable = 0;
        break;
      case ST_SHUTDOWN:
        // §á§â§Ú §á§Ö§â§Ö§Ù§Ñ§Ô§â§å§Ù§Ü§Ö §ã§Ú§Ô§ß§Ñ§Ý §á§â§à§á§Ñ§Õ§Ñ§Ö§ä §ß§Ñ ~5 §Þ§ã, §á§à§ï§ä§à§Þ§å §ß§Ñ§Õ§à §å§Ò§Ö§Õ§Ú§ä§ã§ñ, §é§ä§à §ï§ä§à §Õ§Ö§Û§ã§ä§Ó§Ú§ä§Ö§Ý§î§ß§à §Ó§í§Ü§Ý§ð§é§Ö§ß§Ú§Ö
        Delay_Ms(50);
        if(GPIO_ReadInputDataBit(POWER_OFF_INPUT_PORT, POWER_OFF_INPUT_PIN) == POWER_OFF_INPUT_OFF_VALUE) {
          // §Ó§í§Ü§Ý§ð§é§Ú§Þ §â§Ö§Ý§Ö
          GPIO_WriteBit(POWER_RELAY_OUTPUT_PORT, POWER_RELAY_OUTPUT_PIN, 0);
          // §á§à§Ô§Ñ§ã§Ú§Þ §ã§Ó§Ö§ä§à§Õ§Ú§à§Õ
          PDU_Led(LED_OFF);
          // §Ú §ß§Ñ §Ú§ã§ç§à§Õ§ß§å§ð §á§à§Ù§Ú§è§Ú§ð
          state = ST_STANDBY;
        }
        else {
          state = ST_POWER_ON;
        }
        break;
      default:
        break;
      }
      if(sleep_enable) {
        current_time = overflowTimerCounter;
        if (current_time  >= time_sleep_enable)
          period = current_time - time_sleep_enable;
        else
          period = current_time + (255 - time_sleep_enable);
        if(period > 15) {
          sleep();
          sleep_enable = 0;
          time_sleep_enable = overflowTimerCounter;
        }
      }
      else
        time_sleep_enable = overflowTimerCounter;
    }
}

__attribute__((interrupt("WCH-Interrupt-fast")))
void EXTI7_0_IRQHandler(void)
{
  if(EXTI_GetITStatus(EXTI_Line5)!=RESET) // POWER_OFF
  {
    EXTI_ClearITPendingBit(EXTI_Line5);
    // Sleep exit only
  }
  if(EXTI_GetITStatus(EXTI_Line3)!=RESET) // PDU
  {
    EXTI_ClearITPendingBit(EXTI_Line3);
    currentTimerValue = TIM2->CNT;
    PDU_Handler();
  }
  if(EXTI_GetITStatus(EXTI_Line2)!=RESET) // BUTTON
  {
    EXTI_ClearITPendingBit(EXTI_Line2);
    // Sleep exit only
  }
}

__attribute__((interrupt("WCH-Interrupt-fast")))
void TIM2_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
    {
        // this can be replaced with your code of flag so that in main's that flag can be handled
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
        ++overflowTimerCounter;
        stateFlag.led_flag = 1;
    }
    //GPIO_WriteBit(GPIOD, GPIO_Pin_6, (il == 0) ? (il = Bit_SET) : (il = Bit_RESET));
}
