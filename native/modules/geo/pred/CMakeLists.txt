# Robust orientation, collinearity, coplanarity and classification signs, including
# degeneracies. Numerical fallback stays private.
didpix_declare(geo.pred buf geo.coords)
didpix_library(geo.pred
    PUBLIC geo.coords
    PRIVATE buf
    HEADERS
        include/didpix/geo/pred.hpp
    SOURCES
        src/batch.cpp
        src/detail/determinant.hpp
        src/sign.cpp
    TESTS
        tests/sign.cpp
)
