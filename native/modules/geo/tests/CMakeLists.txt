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
