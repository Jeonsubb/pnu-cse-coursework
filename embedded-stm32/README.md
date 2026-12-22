# 임베디드시스템설계및실험 (2025-2)

STM32 보드 주차별 실습 코드입니다. 5조 팀 실습으로 진행했고 제가 제출한 `main.c`만 모았습니다 (벤더 드라이버, LCD 라이브러리 제외).

| 폴더 | 내용 |
|---|---|
| `week04_scatter` | 레지스터 주소를 직접 매핑한 GPIO 제어, IAR 링커 설정 파일(`.icf`) 메모리 영역 지정 |
| `week05_clock_tree` | RCC 레지스터로 PLL·시스템 클럭 설정 (`SetSysClock`) |
| `week07_interrupt_uart` | 외부 인터럽트(EXTI)로 GPIO 제어, UART 통신 |
| `week08_bluetooth` | USART1(PC)과 USART2(블루투스 모듈) 인터럽트 중계 |
| `week10_adc_lcd` | ADC 값 읽어 LCD 출력 |
| `week11_timer_pwm` | 타이머 인터럽트, PWM 출력, LCD 표시 |
| `week12_dma` | DMA로 ADC 데이터 전송 |
