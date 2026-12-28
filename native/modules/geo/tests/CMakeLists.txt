didpix_add_tests(geo boxes
    boxes/convert.cpp
    boxes/scale.cpp
    boxes/validate.cpp
    boxes/measure.cpp
    boxes/clip.cpp
    boxes/relations.cpp
    boxes/overlap.cpp
    boxes/pairs.cpp
)

didpix_add_tests(geo points
    points/validate.cpp
    points/distance.cpp
    points/extrema.cpp
    points/nearest.cpp
    points/permute.cpp
)

didpix_add_tests(geo paths
    paths/predicates.cpp
    paths/project.cpp
    paths/intersect.cpp
    paths/distance.cpp
    paths/length.cpp
    paths/nearest.cpp
    paths/clip.cpp
    paths/simplify.cpp
)

didpix_add_tests(geo polys
    polys/validate.cpp
    polys/ring.cpp
    polys/measure.cpp
    polys/contains.cpp
    polys/boolean.cpp
    polys/overlap.cpp
)

didpix_add_tests(geo obb
    obb/validate.cpp
    obb/corners.cpp
    obb/fit.cpp
    obb/relations.cpp
    obb/overlap.cpp
)

didpix_add_tests(geo masks
    masks/validate.cpp
    masks/codec.cpp
    masks/measure.cpp
    masks/components.cpp
    masks/boolean.cpp
    masks/overlap.cpp
)
