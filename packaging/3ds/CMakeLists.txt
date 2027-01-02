# Embed the Homebrew Launcher entry. The player supplies DATA on the SD card.
ctr_generate_smdh(OUTPUT carpocalypse2.smdh
    NAME "Carpocalypse 2"
    DESCRIPTION "Carpocalypse 2 for Nintendo 3DS"
    AUTHOR "Carpocalypse 2 contributors")
ctr_create_3dsx(carpocalypse2
    OUTPUT "${PROJECT_BINARY_DIR}/carpocalypse2.3dsx"
    SMDH carpocalypse2.smdh)
