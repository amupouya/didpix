# Standalone host for the real-data comparison. No Python or benchmark runtime in the app.
add_executable(bench.converter.coco EXCLUDE_FROM_ALL
    "${PROJECT_SOURCE_DIR}/apps/converter/benches/coco/main.cpp")
target_link_libraries(bench.converter.coco PRIVATE didpix::apps.converter)
