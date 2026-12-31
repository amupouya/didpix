# The review and service paths do not require a local model runtime.
didpix_declare(apps.autolabel data media ann predict scene)
option(DIDPIX_AUTOLABEL_LOCAL "Include prepared local execution in AutoLabel" ON)

set(families scope profile evidence inbox decide filter prompt run spatial track batch)
set(providers
    data.select data.sample data.snapshot
    ann.proposal ann.edit ann.visibility ann.shape ann.track
    predict.score predict.payload predict.proposal predict.nms predict.prompt
    scene.sensor scene.depth scene.volume scene.clock)
set(headers include/didpix/apps/autolabel/saved.hpp)
if(DIDPIX_AUTOLABEL_LOCAL)
    list(APPEND families local tiles)
    list(APPEND providers predict.tiles predict.run predict.local predict.sam)
    list(APPEND headers include/didpix/apps/autolabel.hpp)
endif()

set(sources)
set(tests)
foreach(family IN LISTS families)
    list(APPEND headers include/didpix/apps/autolabel/${family}.hpp)
    list(APPEND sources src/${family}.cpp)
    list(APPEND tests tests/${family}.cpp)
endforeach()
didpix_library(apps.autolabel
    PUBLIC ${providers}
    HEADERS ${headers}
    SOURCES ${sources} tests/fixture.hpp
    TESTS ${tests}
)
