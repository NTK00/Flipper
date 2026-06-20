# POCSAG French Application Makefile

APP_NAME = pocsag_french
APP_PATH = pocsag_french

# Source files
SRC = \
    $(APP_PATH)/pocsag_french_app.c \
    $(APP_PATH)/pocsag_french_app_i.c \
    $(APP_PATH)/pocsag_french_frequencies.c \
    $(APP_PATH)/radio_device_loader.c \
    $(APP_PATH)/pocsag_french_history.c \
    $(APP_PATH)/scenes/pocsag_french_scene.c \
    $(APP_PATH)/views/pocsag_french_receiver.c \
    $(APP_PATH)/views/pocsag_french_receiver_info.c \
    $(APP_PATH)/protocols/pocsag.c

# Include paths
INCLUDES = \
    -I$(APP_PATH) \
    -I$(APP_PATH)/helpers \
    -I$(APP_PATH)/scenes \
    -I$(APP_PATH)/views \
    -I$(APP_PATH)/protocols

# Application definition
APP_DEFINITION = $(APP_PATH)/application.fam

# Build command
build: $(APP_DEFINITION) $(SRC)
	@echo "Building POCSAG French application..."
	# This would be built as part of the Flipper Zero firmware build system

# Clean
clean:
	rm -rf *.o *.elf *.bin

.PHONY: build clean
