# 📟 Scrolling Text & Battery Indicator — STM8L-DISCOVERY

**Author:** AVKROBOTICS  
**Location:** Kyiv, Ukraine (2026)  
**Platform:** STMicroelectronics **STM8L-DISCOVERY** (Board **MB963**, MCU **STM8L152C6T6**, 8-bit Ultra-Low-Power CPU @ 16 MHz / 2 MHz default HSI div8, 32 KB Flash, 2 KB RAM)

---

## 📸 Hardware & Display Preview

| Scrolling Text on LCD | STM8L-DISCOVERY (MB963) Board |
| :---: | :---: |
| ![Scrolling Text](docs/LESHA.png) | ![STM8L-DISCOVERY Board](docs/STM8L.png) |

---

## 📖 Project Overview

This embedded project implements a right-to-left **scrolling text marquee** combined with a **4-segment battery charge level bar** on the onboard 6-digit, 13-segment glass LCD of the **STM8L-DISCOVERY** evaluation board.

The firmware is designed for **low-cost, ultra-low-power battery-operated devices and power supplies** that require clear status output without external display controllers or backlights.

### 🎯 Key Goals
* **Smooth Right-to-Left Scrolling Text:** Displays `"      HELLO LESHA STM8L DISCOVERY      "` across six 13-segment alphanumeric LCD characters using `LCD_GLASS_ScrollSentence()`.
* **Animated Battery Charge Bar:** Cycles the 4-bar battery indicator (`bar_level` `0..4`) via `LCD_GLASS_DisplayBar()` to visualize charge status.
* **Onboard LED Status & Timer Diagnostics:** Uses `PC7` (`LD3`) and `PE7` (`LD4`) alongside `TIM2` (`1 Hz` update interrupt) for background timing and ADC verification.

---

## 🛠️ Hardware Specifications

| Component | Pinout / Peripheral | Technical Details |
| :--- | :--- | :--- |
| **Evaluation Board** | **STM8L-DISCOVERY** (MB963) | Integrated ST-LINK/V2 (SWIM) + glass LCD |
| **Microcontroller** | **STM8L152C6T6** | 8-bit Ultra-Low-Power STM8L core (32 KB Flash, 2 KB RAM) |
| **System & LCD Clocks** | `CLK_Peripheral_LCD`, `CLK_Peripheral_RTC` (`LSE`), `CLK_Peripheral_TIM2` | Default 2 MHz HSI (`16 MHz / 8`), `LSE` 32.768 kHz RTC/LCD clock |
| **Display** | Onboard **6-digit × 13-segment** LCD | Driven via `stm8l_discovery_lcd.c` (`LCD_GLASS_DisplayString`, `LCD_GLASS_ScrollSentence`, `LCD_GLASS_DisplayBar`) |
| **Timer** | **TIM2** (`Prescaler_128`, `Period = 15625`) | Configured for ~1 Hz periodic update interrupt (`2 MHz / 128 / 15625 = 1 Hz`) |
| **Status LEDs** | `PC7` (**LD3**), `PE7` (**LD4**) | Configured as fast Push-Pull outputs (`GPIO_Mode_Out_PP_Low_Fast`) |

---

## 🔍 Firmware Code Analysis (`main.c`)

### 1. Initialization Sequence
1. **Peripheral Clocks:** Enables `RTC`, `LCD` (clocked from `LSE`), and `TIM2`.
2. **GPIO Setup:** Initializes `PC7` (green LED `LD3`) and `PE7` (blue LED `LD4`) as push-pull outputs.
3. **LCD Startup:** Calls `LCD_GLASS_Init()`, displays `"HELLO"` followed by `"LESHA"`, clears the screen, and draws the initial battery bar (`LCD_GLASS_DisplayBar(bar_level)`).
4. **TIM2 Configuration:** Resets `TIM2` (`TIM2_DeInit()`), sets `Prescaler = 128` and `Auto-Reload = 15625` (~1 interrupt per second at 2 MHz SYSCLK), enables `TIM2_IT_Update`, and enables global interrupts (`_asm("rim\n")`).

### 2. Main Loop Execution & Critical Sections
Inside `while (1)`:
* Interrupts are temporarily masked (`_asm("sim\n")`) around `LCD_GLASS_DisplayBar(bar_level)` and `LCD_GLASS_ScrollSentence(...)` and re-enabled (`_asm("rim\n")`) afterward to protect `LCD_RAM` register writes.
* `bar_level` oscillates between `0` and `4` (`0 -> 1 -> 2 -> 3 -> 4 -> 3 -> ...`) on each pass.
* `LCD_GLASS_ScrollSentence((uint8_t*)"      HELLO LESHA STM8L DISCOVERY      ", 1, 40)` performs a full blocking scroll pass with a `40` delay factor.

### 3. Root Cause of the Interrupt vs. Scrolling Issue
* **Pending Interrupt Flag Lockup / ISR Re-entry:** Because `LCD_GLASS_ScrollSentence()` executes a long blocking delay loop while interrupts are masked (`sim`), the `TIM2` update flag (`TIM2_FLAG_Update`) triggers during the scroll. As soon as `_asm("rim\n")` executes, the CPU immediately jumps into `TIM2_UPD_OVF_TRG_BRK_IRQHandler`. If `TIM2_ClearITPendingBit(TIM2_IT_Update)` is missing in the ISR, the CPU re-enters the ISR infinitely and never returns to `while (1)` to advance the scrolling text.
* **Blocking Scroll Architecture:** `LCD_GLASS_ScrollSentence()` blocks execution for the entire sentence rather than shifting one character per timer tick.
* **Independent ADC Verification:** Because `TIM2` continues firing independently, ADC battery voltage sampling placed inside the `TIM2` ISR runs reliably even when the blocking LCD scroll loop is stalled.

---

## 🔧 Recommended Next Steps

* [ ] Ensure `TIM2_ClearITPendingBit(TIM2_IT_Update)` is called at the end of `TIM2_UPD_OVF_TRG_BRK_IRQHandler` in `stm8l15x_it.c`.
* [ ] Replace the blocking `LCD_GLASS_ScrollSentence()` call with a non-blocking 6-character sliding window updated on a flag set by `TIM2` every `250–300 ms`.
* [ ] Connect the internal `ADC1` (`ADC_Channel_Vrefint`) reading directly to `bar_level` (`0..4`) to reflect real battery voltage.

---

## 📜 License & Credits

Developed by **AVKROBOTICS** — Kyiv, Ukraine, 2026.
