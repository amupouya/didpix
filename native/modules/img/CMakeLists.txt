# In-memory pixels, color, resampling, filters, morphology, quality features, descriptors and
# tensor preparation. No file parsing or label policy.
didpix_declare(img buf tensor geo mask)

didpix_declare(img.view tensor.view tensor.layout buf)
didpix_library(img.view
    PUBLIC tensor.view tensor.layout
    PRIVATE buf
    HEADERS include/didpix/img/view.hpp
    SOURCES src/view.cpp
    TESTS tests/view.cpp
)
