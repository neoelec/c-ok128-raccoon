# 어셈블리와 C언어로 익히는 AVR ATmega128 마스터 (OK-128)

도서 **《어셈블리와 C언어로 익히는 AVR ATmega128 마스터》** (윤덕용 저)의 **OK-128 V2.2** 트레이닝 키트용 C 실습 예제 소스 코드 모음집(현대 `avr-gcc` / `avr-libc` 포팅본)입니다.

## 📖 도서 정보
* **도서명**: 어셈블리와 C언어로 익히는 AVR ATmega128 마스터 (AVR ATmega128 마스터)
* **저자**: 윤덕용
* **ISBN**: 978-89-7101-758-6 (89-7101-758-9)
* **출판사**: OHM사

---

## 🛠️ 하드웨어 사양 및 개발 환경

### OK-128 V2.2 하드웨어 사양
* **CPU / 클럭**: Atmel `ATmega128-16AI` @ `16 MHz`
* **내장 메모리**: `128 KB` ISP Flash, `4 KB` 내장 SRAM (`0x0100`~`0x10FF`), `4 KB` 내장 EEPROM
* **CPU 직접 제어 I/O**:
  * 키 입력 4개(`KEY1`~`KEY4`, `PF4`~`PF7`), 외부 인터럽트 입력(`INT6`/`PE6` · `INT7`/`PE7`), 리셋 스위치
  * 상태표시 LED 4개(`LED1`~`LED4`, `PB4`~`PB7`), `+5V` 부저(`PE2`), 스피커 출력(`OC3A`/`PE3`), PWM 출력(`OC0`/`PB4`, `OC1A`/`PB5`)
  * 내장 10비트 A/D 컨버터(`ADC3`/`PF3` 가변저항 `VR1` · `ADC2`/`PF2` 비증폭 `LM35DZ` · `ADC1`/`PF1` 증폭 `LM35DZ`) 및 아날로그 비교기(`1.23V` 기준전압 비교)
  * `DAC0800` 8비트 D/A 컨버터(`PORTB` 병렬 출력)
  * 직렬통신 및 시리얼 메모리: 2채널 RS-232C(`USART0` `PE0`/`PE1`, `USART1` `PD2`/`PD3`), SPI 시리얼 EEPROM `AT93C56`(`PB0`~`PB3`), TWI(I²C) 시리얼 EEPROM `AT24C16`(`PD0`/`PD1`), ISP 및 JTAG 커넥터
* **외부 메모리 매핑 I/O (`0x2000`~`0x230F`, 외부 버스 `1 wait`)**:
  * `0x2000` (`LCD_DATABUS`) / `0x2100` (`LCD_CONTROL`): 16자×2행 텍스트형 LCD 모듈(`HC16202NY-LY`) 및 128×64 도트 그래픽형 LCD 모듈(`HG12605NY-LY`, 백라이트 지원)
  * `0x2000` (`LCD_DATABUS`) / `0x2200` (`DIG_SELECT`): 8자리 7-세그먼트 LED(데이터 버스 `0x2000` 공유, 자리 선택 `0x2200`)
  * `0x2300`~`0x230F` (`RTC_SECOND`~`RTC_FLAG`): `DS12C887` 배터리 백업 리얼타임 클럭 (RTC)

### 빌드 툴체인
* **언어 표준**: GNU C17 (`-std=gnu17`)
* **컴파일러 / 툴체인**: `avr-gcc`, `avr-libc`, `avr-objcopy`, `avr-objdump`, `avr-size`, `avr-nm`, `avrdude`
* **빌드 프레임워크**: GNU Make + [`mk-build-raccoon`](../mk-build-raccoon) (`gcc_avr.mk`)

---

## 📂 디렉토리 구조 및 실습 안내

* **`inc/`**: 공용 키트 및 그래픽 LCD 헤더 (`ok128.h`, `glcd5x7.h`, `glcd128.h`)
* **`src_c/`**: 공용 키트 초기화, 텍스트 LCD, 7-세그먼트 및 그래픽 LCD(5×7 영문 · 8×16 영문/16×16 한글 조합형) 드라이버 (`ok128.c`, `glcd5x7.c`, `glcd128.c`)
* **`prj_avr.mk`**: `mk-build-raccoon/gcc_avr.mk`를 사용하는 프로젝트 공통 빌드 설정

도서는 전 4장(`제1장` ATmega128의 구조와 기능, `제2장` 내장 I/O 기능, `제3장` OK-128 키트 및 개발 툴, `제4장` 어셈블리와 C언어 프로그래밍)으로 구성되어 있으며, `Exp01`~`Exp17` 디렉토리(총 63개)는 **제4장의 각 절(`4.1절`~`4.17절`)** 에 대응합니다.

| 절 | 주제 | 실습 디렉토리 |
| :--- | :--- | :--- |
| **4.1 (`Exp01`)** | ATmega128의 기본적인 프로그래밍 (1) (포트 제어 및 헤더 분리) | `Exp01_1`, `Exp01_1a`, `Exp01_2`, `Exp01_2a` |
| **4.2 (`Exp02`)** | ATmega128의 기본적인 프로그래밍 (2) (키 입력, 시간 지연, 비트 제어) | `Exp02_1` ~ `Exp02_4` |
| **4.3 (`Exp03`)** | 텍스트 LCD 모듈 응용 프로그램 (문자열, 사용자 정의 문자, 정수·실수 표시) | `Exp03_1` ~ `Exp03_4` |
| **4.4 (`Exp04`)** | 타이머/카운터 및 인터럽트 프로그래밍 (`Timer0` / `Timer1` / `Timer3`, 스톱워치) | `Exp04_1` ~ `Exp04_4` |
| **4.5 (`Exp05`)** | 타이머를 이용한 PWM 제어 프로그램 (`OC0`, `OC1A`, 가변 주파수·듀티) | `Exp05_1` ~ `Exp05_3` |
| **4.6 (`Exp06`)** | 타이머를 이용한 디지털 시계 프로그램 (텍스트 LCD, 7-세그먼트, 시각 조정) | `Exp06_1` ~ `Exp06_3` |
| **4.7 (`Exp07`)** | 타이머를 이용한 음악연주 및 효과음 발생 프로그램 (`OC3A`) | `Exp07_1` ~ `Exp07_3` |
| **4.8 (`Exp08`)** | A/D 컨버터 및 아날로그 비교기 응용 프로그램 (`VR1`, `LM35DZ`, 차동 입력) | `Exp08_1` ~ `Exp08_6` |
| **4.9 (`Exp09`)** | D/A 컨버터 응용 프로그램 (`DAC0800`: 삼각파, 정현파, 가변 주파수·전압) | `Exp09_1` ~ `Exp09_5` (`Exp09_1a`, `Exp09_2a` 포함) |
| **4.10 (`Exp10`)** | RS-232C 직렬통신 프로그램 (`USART0` / `USART1` 폴링 및 인터럽트) | `Exp10_1` ~ `Exp10_4` |
| **4.11 (`Exp11`)** | SPI 직렬통신 응용 프로그램 (`AT93C56` 시리얼 EEPROM 읽기/쓰기) | `Exp11_1` |
| **4.12 (`Exp12`)** | TWI 직렬통신 응용 프로그램 (`AT24C16` 시리얼 EEPROM 읽기/쓰기) | `Exp12_1` |
| **4.13 (`Exp13`)** | 7세그먼트 LED 응용 프로그램 (정적·동적 구동 및 온도 표시) | `Exp13_1` ~ `Exp13_3` |
| **4.14 (`Exp14`)** | `DS12C887` RTC 응용 프로그램 (텍스트 LCD 및 7-세그먼트 디지털 시계) | `Exp14_1`, `Exp14_2` |
| **4.15 (`Exp15`)** | 그래픽 LCD 모듈 응용 프로그램 (`HG12605NY-LY` 도형 및 5×7 영문 표시) | `Exp15_1` ~ `Exp15_3` |
| **4.16 (`Exp16`)** | 그래픽 LCD 한글 표시 프로그램 (8×16 영문 및 16×16 조합형 한글·디지털 시계) | `Exp16_1` ~ `Exp16_3` |
| **4.17 (`Exp17`)** | ATmega128 기타 응용 프로그램 (내장 EEPROM, 워치독, 외부 인터럽트, `printf` 스트림) | `Exp17_1` ~ `Exp17_7` (`Exp17_1a` 포함) |

---

## 🚀 빌드 및 업로드 방법

각 실습 디렉토리에는 개별 `Makefile`이 포함되어 있으며, 루트의 [`prj_avr.mk`](prj_avr.mk)를 참조합니다. 실수 포맷(`%f`)을 사용하는 `Exp17_5`~`Exp17_7`은 개별 `Makefile`에 `-Wl,-u,vfprintf -lprintf_flt` 링크 옵션이 설정되어 있습니다.

### 1. 개별 예제 빌드 및 ISP 업로드
```bash
$ cd Exp16_1
$ make clean && make
# 상세 컴파일 명령 확인 시: make V=1
# 산출물: bin/Exp16_1.elf, bin/Exp16_1.hex, bin/Exp16_1.eep, bin/Exp16_1.lss, bin/Exp16_1.sym, bin/Exp16_1.map

# ISP 프로그래머를 통한 업로드 (기본 AVRDUDE_PROGRAMMER=usbtiny)
$ make avrdude AVRDUDE_PROGRAMMER=stk500v2 AVRDUDE_PORT="-P /dev/ttyUSB0"
```

### 2. 전체 예제 일괄 컴파일 및 정리
```bash
# 전체 63개 예제 일괄 컴파일
$ for dir in Exp*; do make -C "$dir" clean && make -C "$dir" || break; done

# 전체 빌드 산출물 정리
$ for dir in Exp*; do make -C "$dir" clean; done
```
