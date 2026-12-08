#include "stm8l15x.h"
#include "stm8l_discovery_lcd.h"
#include "stm8l15x_gpio.h"
#include "stm8l15x_tim2.h"



void Delay(uint32_t nCount) {
    while (nCount != 0) nCount--;
}

void main(void) {
    /* Змінні для керування баром */
    int8_t bar_level = 0;
    int8_t direction = 1;

    /* 1. Увімкнення тактування */
    CLK_PeripheralClockConfig(CLK_Peripheral_RTC, ENABLE);
    CLK_PeripheralClockConfig(CLK_Peripheral_LCD, ENABLE);
    CLK_RTCClockConfig(CLK_RTCCLKSource_LSE, CLK_RTCCLKDiv_1);
		/* Увімкнення тактування таймера */
		CLK_PeripheralClockConfig(CLK_Peripheral_TIM2, ENABLE);
		
		/* Увімкнення тактування таймера */
    CLK_PeripheralClockConfig(CLK_Peripheral_TIM2, ENABLE);
		
		/* Налаштування PC7 (LD3) та PE7 (LD4) як Push-Pull виходи */
		GPIO_Init(GPIOC, GPIO_Pin_7, GPIO_Mode_Out_PP_Low_Fast);
		GPIO_Init(GPIOE, GPIO_Pin_7, GPIO_Mode_Out_PP_Low_Fast);
		
		/* 2. Повна ініціалізація дисплея */
    LCD_GLASS_Init(); 
			/* Налаштування TIM2: 
			Частота STM8L за замовчуванням ~2МГц.
			Prescaler 1024, Period 1000 => приблизно 0.5 сек */
		//TIM2_TimeBaseInit(TIM2_Prescaler_1024, TIM2_CounterMode_Up, 1000);
		// 2 000 000 Гц / 128 / 8000 = ~2 рази на секунду
		//TIM2_TimeBaseInit(TIM2_Prescaler_128, TIM2_CounterMode_Up, 8000);
		// Збільште період до максимуму (65535)
		//TIM2_TimeBaseInit(TIM2_Prescaler_128, TIM2_CounterMode_Up, 65535);
		/* Дозволяємо переривання по оновленню (Update) */
		//TIM2_ITConfig(TIM2_IT_Update, ENABLE);

		/* Вмикаємо таймер */
		//TIM2_Cmd(ENABLE);

		/* Дозволяємо глобальні переривання */
		//enableInterrupts();
		/* 2. РОЗКОМЕНТУЙТЕ НАЛАШТУВАННЯ ТАЙМЕРА */
    // Налаштовуємо таймер на спрацювання приблизно 2 рази на секунду
		TIM2_DeInit(); // Скинути старі налаштування
    //TIM2_TimeBaseInit(TIM2_Prescaler_128, TIM2_CounterMode_Up, 6000);
		// Подільник 32768 зробить тіки дуже рідкими
		//TIM2_TimeBaseInit(TIM2_Prescaler_32768, TIM2_CounterMode_Up, 1000); 
		TIM2_TimeBaseInit(TIM2_Prescaler_128, TIM2_CounterMode_Up, 15625); 

    /* Дозволяємо переривання по оновленню */
    TIM2_ITConfig(TIM2_IT_Update, ENABLE);

    /* Вмикаємо таймер */
    TIM2_Cmd(ENABLE);

		_asm("rim\n"); /* Команда ввімкнення переривань на рівні процесора */

    /* 2. Повна ініціалізація дисплея */
    //LCD_GLASS_Init(); 

    /* 3. Початковий напис */
    LCD_GLASS_DisplayString("HELLO");
		//LCD_GLASS_DisplayString("ABCDEF");
		
    Delay(50000); // Невелика пауза перед стартом анімації
		LCD_GLASS_Clear();
		LCD_GLASS_DisplayBar(bar_level); // Одразу повернули бар на екран
		LCD_GLASS_DisplayString("LESHA");
		Delay(50000); // Невелика пауза перед стартом анімації
		LCD_GLASS_Clear();
		LCD_GLASS_DisplayBar(bar_level); // Одразу повернули бар на екран
		//_asm("sim\n"); // Disable interrupts (заборонити)
		GPIO_SetBits(GPIOC, GPIO_Pin_7); // Вмикаємо LD3
		GPIO_ResetBits(GPIOE, GPIO_Pin_7); // Вимикаємо LD4

    while (1) {
			
			  //GPIO_SetBits(GPIOC, GPIO_Pin_7); // Вмикаємо LD3
				//GPIO_ResetBits(GPIOE, GPIO_Pin_7); // Вимикаємо LD4
        // Виводимо поточний рівень (0-4)
				_asm("sim\n"); // Disable interrupts (заборонити)
        LCD_GLASS_DisplayBar(bar_level);
				_asm("rim\n"); /* Команда ввімкнення переривань на рівні процесора */
        // Змінюємо рівень
        bar_level += direction;

        // Перевірка меж: якщо дійшли до 4 — падаємо, якщо до 0 — ростемо
        if (bar_level >= 4) {
            bar_level = 4;
            direction = -1;
        } 
        else if (bar_level <= 0) {
            bar_level = 0;
            direction = 1;
        }
			// Текст обов'язково має мати пробіли на початку/в кінці для гарного ефекту
			_asm("sim\n"); // Disable interrupts (заборонити)
      LCD_GLASS_ScrollSentence((uint8_t*)"      HELLO LESHA STM8L DISCOVERY      ", 1, 40);
			_asm("rim\n"); /* Команда ввімкнення переривань на рівні процесора */
			
        // Швидкість анімації
        Delay(10000); 
    }
}
