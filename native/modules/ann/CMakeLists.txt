# Object identity, class schema, shape attachment, visibility, tracking, coverage, proposals,
# edits, decisions and revision rules. Independent of storage and inference.
didpix_declare(ann geo mask scene)

didpix_declare(ann.attr)
didpix_library(ann.attr
    HEADERS include/didpix/ann/attr.hpp
    SOURCES src/attr.cpp
    TESTS tests/attr.cpp
)

didpix_declare(ann.schema ann.attr)
didpix_library(ann.schema
    PUBLIC ann.attr
    HEADERS include/didpix/ann/schema.hpp
    SOURCES src/schema.cpp src/schema_preview.cpp
    TESTS tests/schema.cpp tests/schema_preview.cpp
)

didpix_declare(ann.object ann.attr ann.schema)
didpix_library(ann.object
    PUBLIC ann.attr ann.schema
    HEADERS include/didpix/ann/object.hpp
    SOURCES src/object.cpp
    TESTS tests/object.cpp
)

didpix_declare(ann.shape ann.object ann.schema geo.coords geo.boxes geo.obb geo.polys geo.frames geo.cuboids mask.runs scene.sensor scene.attr geo.paths mask.measure mask.dense)
didpix_library(ann.shape
    PUBLIC ann.object ann.schema geo.coords geo.boxes geo.obb geo.polys geo.frames geo.cuboids mask.runs scene.sensor scene.attr
    PRIVATE geo.paths mask.measure mask.dense
    HEADERS include/didpix/ann/shape.hpp
    SOURCES src/shape.cpp src/shape_index.cpp
    TESTS tests/shape.cpp
)

didpix_declare(ann.visibility ann.object scene.sensor scene.calib)
didpix_library(ann.visibility
    PUBLIC ann.object scene.sensor scene.calib
    HEADERS include/didpix/ann/visibility.hpp
    SOURCES src/visibility.cpp
    TESTS tests/visibility.cpp
)

didpix_declare(ann.track ann.object ann.shape ann.visibility scene.sensor scene.clock geo.frames geo.coords geo.obb geo.boxes geo.cuboids)
didpix_library(ann.track
    PUBLIC ann.object ann.shape ann.visibility scene.sensor scene.clock
    PRIVATE geo.frames geo.coords geo.obb geo.boxes geo.cuboids
    HEADERS include/didpix/ann/track.hpp
    SOURCES src/track.cpp src/track_interpolate.cpp
    TESTS tests/track.cpp
)

didpix_declare(ann.coverage ann.object ann.schema)
didpix_library(ann.coverage
    PUBLIC ann.object ann.schema
    HEADERS include/didpix/ann/coverage.hpp
    SOURCES src/coverage.cpp
    TESTS tests/coverage.cpp
)

didpix_declare(ann.policy ann.schema)
didpix_library(ann.policy
    PUBLIC ann.schema
    HEADERS include/didpix/ann/policy.hpp
    SOURCES src/policy.cpp
    TESTS tests/policy.cpp
)

didpix_declare(ann.proposal ann.object)
didpix_library(ann.proposal
    PUBLIC ann.object
    HEADERS include/didpix/ann/proposal.hpp
    SOURCES src/proposal.cpp
    TESTS tests/proposal.cpp
)

didpix_declare(ann.review ann.object)
didpix_library(ann.review
    PUBLIC ann.object
    HEADERS include/didpix/ann/review.hpp
    SOURCES src/review.cpp
    TESTS tests/review.cpp
)

didpix_declare(ann.edit ann.attr ann.schema ann.object ann.shape ann.visibility ann.track ann.coverage ann.policy ann.proposal ann.review mask.edit mask.tiles mask.components mask.ops)
didpix_library(ann.edit
    PUBLIC ann.attr ann.schema ann.object ann.shape ann.visibility ann.track ann.coverage ann.policy ann.proposal ann.review mask.edit mask.tiles mask.components
    PRIVATE mask.ops
    HEADERS include/didpix/ann/edit.hpp
    SOURCES src/edit.cpp src/edit_size.cpp
    TESTS tests/edit.cpp
)

didpix_declare(ann.revision ann.edit)
didpix_library(ann.revision
    PUBLIC ann.edit
    HEADERS include/didpix/ann/revision.hpp
    SOURCES src/revision.cpp
    TESTS tests/revision.cpp
)
