# SPDX-License-Identifier: MIT
# Copyright (c) 2026 YOUNGJIN JOO (neoelec@gmail.com)

PRJ_AVR_MK_FILE		:= $(abspath $(lastword $(MAKEFILE_LIST)))
PRJ_AVR_MK_DIR		:= $(patsubst %/,%,$(dir $(PRJ_AVR_MK_FILE)))

I_HDD00			?= $(HOME)/iHDD00
PROJECT_DIR		?= $(I_HDD00)/08.PROJECT

MK_BUILD_RACCOON_DIR	?= $(if $(wildcard $(PRJ_AVR_MK_DIR)/../mk-build-raccoon),$(PRJ_AVR_MK_DIR)/../mk-build-raccoon,$(PROJECT_DIR)/mk-build-raccoon)

INCDIRS			+= $(PRJ_AVR_MK_DIR)/inc
VPATH			+= $(PRJ_AVR_MK_DIR)/src_c

MCU			?= atmega128
F_CPU			?= 16000000

CPPFLAGS		+= -Wextra
CPPFLAGS		+= -Wshadow
CPPFLAGS		+= -ffunction-sections
CPPFLAGS		+= -fdata-sections

CFLAGS			+= -Wstrict-prototypes

LDFLAGS			+= -Wl,--gc-sections

include $(MK_BUILD_RACCOON_DIR)/gcc_avr.mk
