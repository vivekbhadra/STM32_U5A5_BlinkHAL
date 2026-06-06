
# U5A5_BlinkHAL

A hardware-abstracted STM32CubeIDE application project targeting the **NUCLEO-U5A5ZJ-Q** board [4]. This project serves as a standalone test payload and a bootloadable guest application designed to run starting at the relocated flash address of `0x08040000` [4]. It blinks the onboard user LEDs and outputs debug logs over the ST-LINK Virtual COM port [1, 2].

---

## Flash Memory Map & Linker configuration

When configured to be launched by a non-secure bootloader, the flash memory layout is adjusted via the linker script **`STM32U5A5ZJTXQ_FLASH.ld`** [4]. The application's entry point is defined at `Reset_Handler`, and the stack is situated at the highest address of RAM [4]:

```ld
/* Memories definition */
MEMORY
{
  RAM   (xrw) : ORIGIN = 0x20000000, LENGTH = 2496K
  SRAM4 (xrw) : ORIGIN = 0x28000000, LENGTH = 16K
  FLASH (rx)  : ORIGIN = 0x08040000, LENGTH = 768K   /* Relocated guest application slot */
}
```

The system memory allocation for heap management (used by `malloc` and basic C library operations) is handled in **`sysmem.c`** via the `_sbrk` utility [3], ensuring the heap does not collide with the Main Stack Pointer (MSP) [3, 4]. A separate linker script **`STM32U5A5ZJTXQ_RAM.ld`** is available specifically for debug-in-RAM configurations [5].

---

## Essential Relocation & Startup Fixes

To transition this application from a standalone system to a guest application jumped to by a bootloader (such as `U5A5_NonSecure_Test`), three specific overrides must be placed at the very beginning of the `main()` execution thread in **`main.c`** [1]:

### 1. Vector Table Relocation (`VTOR`)
During startup, the processor's default initialization routines can reset the Vector Table Offset Register back to the boot block base (`0x08000000`) [4]. To prevent standard library ticks or peripheral interrupts from resolving back to the bootloader's vector space (which triggers immediate HardFaults), the VTOR is forced to point to the relocated application base [1]:
```c
SCB->VTOR = 0x08040000UL;
```

### 2. Global Interrupt Re-enabling
Because the bootloader disables global interrupts before executing the jump, the CPU begins executing the application with interrupts masked. Since standard delays like `HAL_Delay()` rely on SysTick timer interrupts to increment the tick count [1, 2], interrupts must be explicitly re-enabled [1]:
```c
__enable_irq();
```

### 3. HSI Oscillator Clock Configuration
The default CubeMX template is configured to use the external High-Speed External (HSE) clock in bypass mode [1]. Because the ST-LINK's MCO bypass clock line is physically disconnected by default on standard board hardware, trying to configure this clock on cold boot results in a timeout and hangs the CPU in `Error_Handler()` [1]. 

To fix this, `SystemClock_Config()` is updated to run solely on the internal **HSI (High-Speed Internal) 16 MHz** oscillator [1]:
*   Regulator voltage scaling is set to Scale 4 [1].
*   The HSE oscillator is turned off, and the HSI is turned on with default calibration [1].
*   The system clock source is assigned directly to the HSI, allowing robust standalone operation on cold boot [1].

---

## Serial Console & Redirection

The project provides direct `printf` support to output runtime logs over the ST-LINK Virtual COM port (COM1) [1]. This is accomplished through low-level system integrations:

*   **Buffering Bypass:** Standard `stdout` buffering is disabled right after initialization using `setbuf(stdout, NULL)` to force `printf` to output character streams instantly instead of buffering them in RAM [2].
*   **Syscall Routing:** Character outputs go through `_write` in **`syscalls.c`** [2], which routes characters one by one via the weak function `__io_putchar` [2].
*   **BSP Redirection:** The Board Support Package (BSP) provides the strong implementation of `__io_putchar` to transmit bytes directly over the initialized `COM1` UART instance (`115200` baud, 8 data bits, 1 stop bit, no parity) [1].

---

## Peripheral Exclusions

*   **USB Core Disabled:** Accessing the USB OTG HS registers during `HAL_PCD_Init()` without an active HSE reference clock or an enabled `VDDUSB` power domain triggers an instant BusFault. The `MX_USB_OTG_HS_PCD_Init()` routine is commented out to prevent this hardware-dependent crash [1].
