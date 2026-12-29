# Search only when a selected format needs a private parser.
set(DIDPIX_FMT_ROOT "$ENV{VIRTUAL_ENV}/opt/fmt" CACHE PATH "Optional dataset parser SDK prefix")
add_library(didpix_parsers_${name} INTERFACE IMPORTED)

function(fmt_backend library header)
    find_path(DIDPIX_FMT_${library}_INCLUDE NAMES "${header}"
        HINTS "${DIDPIX_FMT_ROOT}/include" REQUIRED)
    find_library(DIDPIX_FMT_${library}_LIB NAMES "${library}" ${ARGN}
        HINTS "${DIDPIX_FMT_ROOT}/lib" REQUIRED)
    target_include_directories(didpix_parsers_${name} SYSTEM INTERFACE "${DIDPIX_FMT_${library}_INCLUDE}")
    target_link_libraries(didpix_parsers_${name} INTERFACE "${DIDPIX_FMT_${library}_LIB}")
endfunction()

if(name STREQUAL "fmt.record")
    fmt_backend(crc32c crc32c/crc32c.h)
    fmt_backend(z zlib.h zlib zlibstatic)
elseif(name STREQUAL "fmt.yolo")
    fmt_backend(yaml yaml.h)
elseif(name MATCHES "^fmt[.](voc|cvat)$")
    find_path(DIDPIX_FMT_XML_INCLUDE libxml/xmlreader.h
        HINTS "${DIDPIX_FMT_ROOT}/include" PATH_SUFFIXES libxml2 REQUIRED)
    find_library(DIDPIX_FMT_XML_LIB NAMES xml2 libxml2 HINTS "${DIDPIX_FMT_ROOT}/lib" REQUIRED)
    target_include_directories(didpix_parsers_${name} SYSTEM INTERFACE "${DIDPIX_FMT_XML_INCLUDE}")
    target_link_libraries(didpix_parsers_${name} INTERFACE "${DIDPIX_FMT_XML_LIB}")
elseif(name MATCHES "^fmt[.](coco|labelme)$")
    if(name STREQUAL "fmt.labelme")
        fmt_backend(simdutf simdutf.h)
    endif()
    find_path(DIDPIX_FMT_JSON_INCLUDE rapidjson/reader.h HINTS "${DIDPIX_FMT_ROOT}/include" REQUIRED)
    target_include_directories(didpix_parsers_${name} SYSTEM INTERFACE "${DIDPIX_FMT_JSON_INCLUDE}")
endif()
target_link_libraries(didpix_${name} PRIVATE didpix_parsers_${name})
