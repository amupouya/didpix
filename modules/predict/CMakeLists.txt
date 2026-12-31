# Model-specific input and output meaning, class mapping, NMS, tile merging, confidence and
# proposal provenance. No approval or persistence.
didpix_declare(predict model pipe tensor img scene geo mask ann)

didpix_declare(predict.contract model.signature tensor.view tensor.quant tensor.cast)
didpix_library(predict.contract
    PUBLIC model.signature tensor.view tensor.quant
    PRIVATE tensor.cast
    HEADERS include/didpix/predict/contract.hpp
    SOURCES src/contract.cpp
    TESTS tests/contract.cpp
)

didpix_declare(predict.score ann.schema)
didpix_library(predict.score
    PUBLIC ann.schema
    HEADERS include/didpix/predict/score.hpp
    SOURCES src/score.cpp
    TESTS tests/score.cpp
)

didpix_declare(predict.classify predict.score)
didpix_library(predict.classify
    PUBLIC predict.score
    HEADERS include/didpix/predict/classify.hpp
    SOURCES src/classify.cpp
    TESTS tests/classify.cpp
)

didpix_declare(predict.detect predict.classify geo.obb)
didpix_library(predict.detect
    PUBLIC predict.classify geo.obb
    HEADERS include/didpix/predict/detect.hpp
    SOURCES src/detect.cpp
    TESTS tests/detect.cpp
)

didpix_declare(predict.map predict.detect pipe.map geo.polys geo.warp)
didpix_library(predict.map
    PUBLIC predict.detect pipe.map geo.polys
    PRIVATE geo.warp
    HEADERS include/didpix/predict/map.hpp
    SOURCES src/map.cpp
    TESTS tests/map.cpp
)

didpix_declare(predict.nms predict.map geo.polys geo.boxes)
didpix_library(predict.nms
    PUBLIC predict.map
    PRIVATE geo.polys geo.boxes
    HEADERS include/didpix/predict/nms.hpp
    SOURCES src/nms.cpp src/nms_grid.hpp
    TESTS tests/nms.cpp
)

didpix_declare(predict.segment predict.classify mask.runs pipe.map mask.dense)
didpix_library(predict.segment
    PUBLIC predict.classify mask.runs pipe.map
    PRIVATE mask.dense
    HEADERS include/didpix/predict/segment.hpp
    SOURCES src/segment.cpp
    TESTS tests/segment.cpp
)

didpix_declare(predict.spatial predict.classify pipe.map geo.cuboids scene.depth geo.warp)
didpix_library(predict.spatial
    PUBLIC predict.classify pipe.map geo.cuboids scene.depth
    PRIVATE geo.warp
    HEADERS include/didpix/predict/spatial.hpp
    SOURCES src/spatial.cpp
    TESTS tests/spatial.cpp
)

didpix_declare(predict.prompt pipe.map mask.runs tensor.view geo.warp)
didpix_library(predict.prompt
    PUBLIC pipe.map mask.runs tensor.view
    PRIVATE geo.warp
    HEADERS include/didpix/predict/prompt.hpp
    SOURCES src/prompt.cpp
    TESTS tests/prompt.cpp
)

didpix_declare(predict.batch predict.contract predict.detect model.run tensor.layout)
didpix_library(predict.batch
    PUBLIC predict.contract predict.detect model.run
    PRIVATE tensor.layout
    HEADERS include/didpix/predict/batch.hpp
    SOURCES src/batch.cpp
    TESTS tests/batch.cpp
)

didpix_declare(predict.proposal ann.proposal predict.score predict.map)
didpix_library(predict.proposal
    PUBLIC ann.proposal predict.score predict.map
    HEADERS include/didpix/predict/proposal.hpp
    SOURCES src/proposal.cpp
    TESTS tests/proposal.cpp
)

didpix_declare(predict.run predict.batch predict.map pipe.image tensor.compare model.run img.prep)
didpix_library(predict.run
    PUBLIC predict.batch predict.map pipe.image tensor.compare
    PRIVATE model.run img.prep
    HEADERS include/didpix/predict/run.hpp
    SOURCES src/run.cpp
    TESTS tests/run.cpp
)

didpix_declare(predict.tiles predict.run)
didpix_library(predict.tiles
    PUBLIC predict.run
    HEADERS include/didpix/predict/tiles.hpp
    SOURCES src/tiles.cpp
    TESTS tests/tiles.cpp
)

didpix_declare(predict.local predict.contract predict.segment predict.spatial predict.prompt model.run img.prep)
didpix_library(predict.local
    PUBLIC predict.contract predict.segment predict.spatial predict.prompt model.run img.prep
    HEADERS include/didpix/predict/local.hpp
    SOURCES src/local.cpp src/guidance.cpp
    TESTS tests/local.cpp
)

didpix_declare(predict.payload predict.proposal predict.spatial ann.edit)
didpix_library(predict.payload
    PUBLIC predict.proposal predict.spatial ann.edit
    HEADERS include/didpix/predict/payload.hpp
    SOURCES src/payload.cpp
    TESTS tests/payload.cpp
)

didpix_declare(predict.sam predict.prompt predict.segment model.run img.view img.warp)
didpix_library(predict.sam
    PUBLIC predict.prompt predict.segment model.run img.view
    PRIVATE img.warp
    HEADERS include/didpix/predict/sam.hpp
    SOURCES src/sam.cpp
    TESTS tests/sam.cpp
)

didpix_declare(predict.track geo.boxes)
didpix_library(predict.track
    PUBLIC geo.boxes
    HEADERS include/didpix/predict/track.hpp
    SOURCES src/track.cpp
    TESTS tests/track.cpp
)
