
#include "stm32f10x_adc.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_usart.h"
#include "misc.h"
#include "lcd.h"
#include "touch.h"

void Init(void);
void RccInit(void);
void GpioInit(void);
void AdcInit(void);
void DMA_Configure(void);

const int color[12] = {WHITE,CYAN,BLUE,RED,MAGENTA,LGRAY,GREEN,YELLOW,BROWN,BRRED,GRAY};

volatile uint32_t ADC_Value[1];
uint32_t threshold = 150;

int main(){
    
    
    Init();

    LCD_Clear(GRAY);
    
    //TODO: display
    while(1){
        if (ADC_Value[0] < threshold) {
            LCD_Clear(GRAY);
            LCD_ShowNum(50, 50, ADC_Value[0], 5, RED, GRAY);
        } else {
            LCD_Clear(WHITE);
            LCD_ShowNum(50, 50, ADC_Value[0], 5, BLACK, WHITE);
        }
        
    }
}

void Init(void) {
	SystemInit();
	RccInit();
	GpioInit();
	AdcInit();
        DMA_Configure();

	LCD_Init();
	Touch_Configuration();
	Touch_Adjust();
}

void RccInit(void) {
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
}

void GpioInit(void) {
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
}

void AdcInit(void) {
    ADC_InitTypeDef ADC_InitStructure;

    //TODO: ADC1 Configuration
    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;
    ADC_InitStructure.ADC_ScanConvMode = DISABLE;
    ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
    ADC_InitStructure.ADC_NbrOfChannel = 1;
    ADC_Init(ADC1, &ADC_InitStructure);
    
    //Config
    ADC_RegularChannelConfig(ADC1, ADC_Channel_8, 1, ADC_SampleTime_239Cycles5);
    ADC_DMACmd(ADC1, ENABLE);
    ADC_Cmd(ADC1, ENABLE);
    ADC_ResetCalibration(ADC1);

    while(ADC_GetResetCalibrationStatus(ADC1));

    ADC_StartCalibration(ADC1);

    while(ADC_GetCalibrationStatus(ADC1));

    ADC_SoftwareStartConvCmd(ADC1, ENABLE);
}

//TODO
void DMA_Configure(void) {
	DMA_InitTypeDef DMA_Instructure;
    DMA_Instructure.DMA_PeripheralBaseAddr = (uint32_t) &ADC1->DR;
    DMA_Instructure.DMA_MemoryBaseAddr = (uint32_t) &ADC_Value[0];
    DMA_Instructure.DMA_DIR = DMA_DIR_PeripheralSRC;
    DMA_Instructure.DMA_BufferSize = 1;
    DMA_Instructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    DMA_Instructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
    DMA_Instructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
    DMA_Instructure.DMA_MemoryDataSize = DMA_PeripheralDataSize_Word;
    DMA_Instructure.DMA_Mode = DMA_Mode_Circular;
    DMA_Instructure.DMA_Priority = DMA_Priority_High; 
    DMA_Instructure.DMA_M2M = DMA_M2M_Disable; 
    // base peripheral address : ADC1->DR (변환된 데이터가 저장되는 레지스터 주소)

    // base memory address     : ADC_Value[0] (DMA가 데이터를 저장할 메모리 위치)

    // transfer direction      : Peripheral → Memory (ADC → RAM 방향 설정)

    // buffer size             : 전송할 데이터 개수 (1이면 단일값, N이면 버퍼)

    // peripheral increment     : Disable (ADC 레지스터는 고정 주소)

    // memory increment         : Disable or Enable (버퍼 사용 시 Enable)

    // peripheral data size     : 데이터 폭 설정 (보통 HalfWord, 16bit)

    // memory data size         : 버퍼 타입에 맞게 설정 (HalfWord 또는 Word)

    // mode                    : Circular (연속 변환 시 사용, Normal은 1회 전송)

    // priority                : 전송 우선순위 설정 (High 권장)

    // memory to memory        : Disable (주변장치 기반 전송이므로 비활성화)
    
    
    DMA_Init(DMA1_Channel1, &DMA_Instructure);

	DMA_Cmd(DMA1_Channel1, ENABLE);
}
