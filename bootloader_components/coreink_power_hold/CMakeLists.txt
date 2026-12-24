# Bootloader hook (ESP-IDF builds every component in <project>/bootloader_components into the 2nd-stage bootloader).
idf_component_register(SRCS "coreink_power_hold.c")
# The hooks are weak symbols; force the linker to pull this object into the bootloader.
target_link_libraries(${COMPONENT_LIB} INTERFACE "-u bootloader_hooks_include")
