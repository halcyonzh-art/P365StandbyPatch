include libs/NickelHook/NickelHook.mk

override LIBRARY := libp365standbyfix.so
override SOURCES += src/p365standbyfix.c
override CFLAGS  += -Wall -Wextra -Werror

include libs/NickelHook/NickelHook.mk
