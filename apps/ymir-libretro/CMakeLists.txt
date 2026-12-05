add_library(ymir_libretro SHARED
    src/libretro.cpp
    src/cdrom_loader.cpp
    src/vfs.cpp
)

set_target_properties(ymir_libretro PROPERTIES
    OUTPUT_NAME "ymir_libretro"
    PREFIX ""
    POSITION_INDEPENDENT_CODE ON
)

if (NINTENDO_SWITCH2)
    # Switch 2 (libounce): an ELF shared object, made into an NRO by elf2nro
    set_target_properties(ymir_libretro PROPERTIES
        OUTPUT_NAME "ymir_libretro${LIBRETRO_SUFFIX}"
        SUFFIX ".elf"
        NO_SONAME TRUE
    )
    # libounce loads a core only if its DT_SONAME is the NRO's file name
    target_link_options(ymir_libretro PRIVATE "-Wl,-soname,ymir_libretro${LIBRETRO_SUFFIX}.nro")
    target_sources(ymir_libretro PRIVATE switch2/mman.cpp switch2/sysconf.cpp)
endif ()

target_include_directories(ymir_libretro PRIVATE
    include
)

target_link_libraries(ymir_libretro PRIVATE
    ymir::ymir-core
)

target_compile_features(ymir_libretro PUBLIC cxx_std_20)

if (NOT MSVC)
    target_compile_options(ymir_libretro PRIVATE -fvisibility=hidden)
endif ()

if (IPO_SUPPORTED AND Ymir_ENABLE_IPO)
    set_property(TARGET ymir_libretro PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
endif ()
