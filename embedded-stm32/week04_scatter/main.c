/* Bit shifter */
#define BIT(x)                                  (1 << (x))

/* Base address */
#define RCC_BASE_ADDR                           0x40021000
#define PORT_A_BASE_ADDR                        0x40010800
#define PORT_B_BASE_ADDR                        0x40010C00
#define PORT_C_BASE_ADDR                        0x40011000
#define PORT_D_BASE_ADDR                        0x40011400

/* RCC */
#define GPIOx_CRL_ADDR_OFFSET                   0x00
#define RCC_APB2ENR_ADDR_OFFSET                 0x18
#define RCC_APB2ENR                             ((volatile unsigned *)(RCC_BASE_ADDR + RCC_APB2ENR_ADDR_OFFSET))
#define RCC_APB2ENR_IOPAEN                      0x00000004
#define RCC_APB2ENR_IOPBEN                      0x00000008
#define RCC_APB2ENR_IOPCEN                      0x00000010
#define RCC_APB2ENR_IOPDEN                      0x00000020

/* Port configuration register low/high */
#define GPIOx_CRH_ADDR_OFFSET                   0x04
#define GPIOA_CRL                               ((volatile unsigned *)(PORT_A_BASE_ADDR + GPIOx_CRL_ADDR_OFFSET))
#define GPIOB_CRL                               ((volatile unsigned *)(PORT_B_BASE_ADDR + GPIOx_CRL_ADDR_OFFSET))
#define GPIOB_CRH                               ((volatile unsigned *)(PORT_B_BASE_ADDR + GPIOx_CRH_ADDR_OFFSET))
#define GPIOC_CRL                               ((volatile unsigned *)(PORT_C_BASE_ADDR + GPIOx_CRL_ADDR_OFFSET))
#define GPIOC_CRH                               ((volatile unsigned *)(PORT_C_BASE_ADDR + GPIOx_CRH_ADDR_OFFSET))
#define GPIOD_CRL                               ((volatile unsigned *)(PORT_D_BASE_ADDR + GPIOx_CRL_ADDR_OFFSET))
#define GPIOD_CRH                               ((volatile unsigned *)(PORT_D_BASE_ADDR + GPIOx_CRH_ADDR_OFFSET))

/* Bit set/reset register */
#define GPIOx_BSRR_ADDR_OFFSET                  0x10
#define GPIOx_BRR_ADDR_OFFSET                   0x14
#define GPIOC_BSRR                              ((volatile unsigned *)(PORT_C_BASE_ADDR + GPIOx_BSRR_ADDR_OFFSET))
#define GPIOC_BRR                               ((volatile unsigned *)(PORT_C_BASE_ADDR + GPIOx_BRR_ADDR_OFFSET))

#define GPIOD_BSRR                              ((volatile unsigned *)(PORT_D_BASE_ADDR + GPIOx_BSRR_ADDR_OFFSET))

/* Input data register */
#define GPIOx_IDR_ADDR_OFFSET                   0x08
#define GPIOA_IDR                               ((volatile unsigned *)(PORT_A_BASE_ADDR + GPIOx_IDR_ADDR_OFFSET))
#define GPIOB_IDR                               ((volatile unsigned *)(PORT_B_BASE_ADDR + GPIOx_IDR_ADDR_OFFSET))
#define GPIOC_IDR                               ((volatile unsigned *)(PORT_C_BASE_ADDR + GPIOx_IDR_ADDR_OFFSET))
#define GPIOD_IDR                               ((volatile unsigned *)(PORT_D_BASE_ADDR + GPIOx_IDR_ADDR_OFFSET))

void delay() {
  int i;
  for (i = 0; i < 10000000; i++) {}
}

int main() {
    // #### TODO 1: Clock enable ####
    /* RCC: IOPBEN, IOPCEN, IOPDEN */
    *RCC_APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_IOPBEN | RCC_APB2ENR_IOPCEN | RCC_APB2ENR_IOPDEN;
    
    // #### TODO 2: Port configuration ####
    /* Port configuration register */
    // KEY Button: PC4, PB10, PC13, PA0 - input mode with pull-up / pull-down
    *GPIOC_CRL &= 0xFFF0FFFF;
    *GPIOC_CRL |= 0x80000;
    
    *GPIOB_CRH &= 0xFFFFF0FF;
    *GPIOB_CRH |= 0x800;
    
    *GPIOC_CRH &= 0xFF0FFFFF;
    *GPIOC_CRH |= 0x800000;
    
    *GPIOA_CRL &= 0xFFFFFFF0;
    *GPIOA_CRL |= 0x8;   

    // Relay module: PC8, PC9 - General purpose output push-pull mode
    
    *GPIOC_CRH &= 0xFFFFFFF0;
    *GPIOC_CRH |= 0x3;
    *GPIOC_CRH &= 0xFFFFFF0F;
    *GPIOC_CRH |= 0x30;
    
    // #### TODO 3: Main Algorithm ####
    /* turn off the relays */
    *GPIOC_BSRR |= 0x1000000;
    *GPIOC_BSRR |= 0x2000000;

    while (1) {
      // KEY1 (PC4) off-on
      if (!(*GPIOC_IDR & 0x10)) {
        *GPIOC_BSRR |= 0x1000000;
        *GPIOC_BSRR |= 0x200;
      }
      // KEY2 (PB10) on-off
      if (!(*GPIOB_IDR & 0x400)) {
        *GPIOC_BSRR |= 0x2000000;
        *GPIOC_BSRR |= 0x100;
       }
      // KEY3 (PC13)
      if (!(*GPIOC_IDR & 0x2000)) {
        *GPIOC_BSRR |= 0x1000000;
        *GPIOC_BSRR |= 0x200;
        delay();
        *GPIOC_BSRR |= 0x2000000;
        *GPIOC_BSRR |= 0x100;
        delay();
        *GPIOC_BSRR |= 0x1000000;
        *GPIOC_BSRR |= 0x2000000;
      }
      // KEY4 (PA0) off-off
      if (!(*GPIOA_IDR & 0x1)) {
        *GPIOC_BSRR |= 0x1000000;
        *GPIOC_BSRR |= 0x2000000;
      }
    }
     
}