#include "stm32f10x.h"
#include "stm32f10x_exti.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_usart.h"
#include "stm32f10x_rcc.h"
#include "misc.h"

// ===================== 사용 함수 =====================
static void RCC_Configure(void);
static void GPIO_Configure(void);
static void EXTI_Configure(void);
static void USART1_Init(void);
static void NVIC_Configure(void);

static void Delay(void);
static void ledOn(int i);
static void ledOff(int i);
static void allLedOff(void);
static void setDirection(char d);
static char getDirection(void);
static void sendDataUART1(uint16_t data);

// ===================== 전역 변수/상수 =====================
#define NUM_LED 4
#define UART_BUF_LEN 8

static volatile char direction = 'a'; // 'a' 또는 'b'
static const char buf[] = "TEAM05\r\n"; // TODO-0: 자신의 팀 문자열로 변경
static volatile char doUartSend = 0;    // 메인 루프에서 플래그 확인

// ===================== IRQ Handlers =====================
void USART1_IRQHandler(void) {
    // TODO-7: 수신 인터럽트 처리
    //uint16_t word = USART_ReceiveData(USART1);         
    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET) { 
        // (uint8_t)로 캐스팅 후 'a'/'b' 비교 → 방향 변경
      
        uint16_t word = USART_ReceiveData(USART1); 
        if ((uint8_t)word == 'a') setDirection('a');
        if ((uint8_t)word == 'b') setDirection('b');
       
        USART_ClearITPendingBit(USART1, USART_IT_RXNE); 
    }
}

void EXTI4_IRQHandler(void) {   // S1: PC4
    // TODO-8: 인터럽트 라인4 확인 → 버튼이 눌리면 방향 'a'로 변경
    if (EXTI_GetITStatus(EXTI_Line4) != RESET) {
		// 버튼 눌림 확인
      if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_4) == Bit_RESET) {
        setDirection('a');
      }
	EXTI_ClearITPendingBit(EXTI_Line4);
    }
}

void EXTI15_10_IRQHandler(void) { // S2: PB10, S3: PC13
    

    if (EXTI_GetITStatus(EXTI_Line10) != RESET) {
        // TODO-9-1: EXTI_Line10 (S2) → 버튼 눌리면 방향 'b'로 변경 후 pending bit 클리어
        if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_10) == Bit_RESET) {
          setDirection('b');
        }
	EXTI_ClearITPendingBit(EXTI_Line10);
	}
    if (EXTI_GetITStatus(EXTI_Line13) != RESET) {
        // TODO-9-2: EXTI_Line13 (S3) → 버튼 눌리면 doUartSend = 1; 후 pending bit 클리어
	if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_13) == Bit_RESET) {
          doUartSend = 1;
        }	
        EXTI_ClearITPendingBit(EXTI_Line13);
	}
}

// ===================== 클럭 설정 =====================
static void RCC_Configure(void) {
    // TODO-1: 주변장치 클럭 활성화
    // 본 실험에서 GPIOA, GPIOB, GPIOC, GPIOD, AFIO, USART1 사용
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
}

// ===================== GPIO 설정 =====================
static void GPIO_Configure(void) {
    GPIO_InitTypeDef GPIO_InitStructure;

    // TODO-2-1: 버튼 입력 핀 설정
    /* Button S1, S3 PC4, PC13*/
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_13 ;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    /* Button S2 PB10*/
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;
    GPIO_Init(GPIOB, &GPIO_InitStructure);



    // TODO-2-2: LED 출력 핀 설정    
    /* LED PD2,3,4,7*/
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(GPIOD, &GPIO_InitStructure);


    // TODO-2-3: UART 핀 설정
    //TX PA9
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    //RX PA10
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

}

// ===================== EXTI 설정 =====================
static void EXTI_Configure(void) {
    EXTI_InitTypeDef EXTI_InitStructure;

    // TODO-3: 버튼 핀을 EXTI 라인과 매핑하고 Falling Edge로 트리거 설정
    // User S1 Button PC4
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource4);
    EXTI_InitStructure.EXTI_Line = EXTI_Line4;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    // User S2 Button PB10
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource10);
    EXTI_InitStructure.EXTI_Line = EXTI_Line10;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);


    // User S3 Button PC13
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource13);
    EXTI_InitStructure.EXTI_Line = EXTI_Line13;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

}

// ===================== USART1 설정 =====================
static void USART1_Init(void) {
    USART_InitTypeDef USART1_InitStructure;

    // TODO-4: USART1 기본 설정 및 활성화
    USART_Cmd(USART1, ENABLE);
    USART1_InitStructure.USART_BaudRate = 28800;
    USART1_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART1_InitStructure.USART_StopBits = USART_StopBits_1;
    USART1_InitStructure.USART_Parity = USART_Parity_No;
    USART1_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART1_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_Init(USART1, &USART1_InitStructure);
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
    
}

// ===================== NVIC 설정 =====================
static void NVIC_Configure(void) {
    NVIC_InitTypeDef NVIC_InitStructure;

    // 우선순위 그룹 설정
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    // User S1 Button PC4
    NVIC_InitStructure.NVIC_IRQChannel = EXTI4_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x00;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x00;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    // TODO-5-1: User S2, S3 Button PB10 PC13
    NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x00;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x00;
    NVIC_Init(&NVIC_InitStructure);

    // TODO-5-2: UART1
    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x00;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x00;
    NVIC_Init(&NVIC_InitStructure);
}

// ===================== 유틸리티 =====================
static void Delay(void) {
    for (volatile int i = 0; i < 2000000; i++) {}
}

static void ledOff(int i) {
	switch (i) {
	case 1:
		GPIO_SetBits(GPIOD, GPIO_Pin_2);
		break;
	case 2:
		GPIO_SetBits(GPIOD, GPIO_Pin_3);
		break;
	case 3:
		GPIO_SetBits(GPIOD, GPIO_Pin_4);
		break;
	case 4:
		GPIO_SetBits(GPIOD, GPIO_Pin_7);
		break;
	default:
		break;
	}
}

static void ledOn(int i) {
	switch (i) {
	case 1:
		GPIO_ResetBits(GPIOD, GPIO_Pin_2);
		break;
	case 2:
		GPIO_ResetBits(GPIOD, GPIO_Pin_3);
		break;
	case 3:
		GPIO_ResetBits(GPIOD, GPIO_Pin_4);
		break;
	case 4:
		GPIO_ResetBits(GPIOD, GPIO_Pin_7);
		break;
	default:
		break;
	}
}

static void allLedOff(void) {
    for (int i = 1; i <= NUM_LED; i++) ledOff(i);
}

static void setDirection(char d) { direction = d; }
static char getDirection(void) { return direction; }

static void sendDataUART1(uint16_t data) {
	while ((USART1->SR & USART_SR_TC) == 0);
	USART_SendData(USART1, data);
}

// ===================== main =====================
int main(void) {
    int ledIndex = 0;

    SystemInit();
    RCC_Configure();      // TODO-1
    GPIO_Configure();     // TODO-2
    EXTI_Configure();     // TODO-3
    USART1_Init();        // TODO-4
    NVIC_Configure();     // TODO-5

    while (1) {
        // TODO-6: getDirection()에 따라 ledIndex 갱신
      if (getDirection() == 'a') {
        ledIndex++;
        if (ledIndex >= 4) ledIndex=0;
      }
      else if (getDirection() == 'b') {
        if (ledIndex == 0) ledIndex = 3;
        else ledIndex--;
      }

        allLedOff();
        ledOn(ledIndex + 1);
        
        // UART 전송 트리거
        if (doUartSend == 1) {
            doUartSend = 0;
            // TODO-10: buf 문자열을 UART로 전송 (sendDataUART1 반복 호출)
            for (int i=0; i<8; i++) {
              sendDataUART1(buf[i]);
        }
    }
    Delay();
    }
}
