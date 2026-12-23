LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE := noenexcamera64
LOCAL_SRC_FILES := main.cpp mod/logger.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH) $(LOCAL_PATH)/aml-psdk
LOCAL_CPPFLAGS += -std=c++17 -O2 -DNDEBUG
LOCAL_CFLAGS += -O2 -DNDEBUG
LOCAL_LDLIBS += -llog
include $(BUILD_SHARED_LIBRARY)
