# What the game needs to be an Android app. The port asks for all of it through src/port/sdl3/host.h and touch.h, and
# knows nothing of Android itself. packaging/android turns the result into an APK.
#
# These files are part of c2_platform, because that is where they are called from.
target_sources(c2_platform PRIVATE
    # In every SDL3 build: C2_TOUCH_CONTROLS=1 turns the pads on on a computer too, which is how to try them.
    touch.c
    touch_art.c
    touch_art.h
    touch_layout.h
)
if(ANDROID)
    target_sources(c2_platform PRIVATE
        apk_manifest.h
        first_run_data.c
        first_run_data.h
        host.c
        launch_window.h
    )
endif()
