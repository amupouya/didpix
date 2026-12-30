# Generate known PNG inputs without exposing the codec through Doctor.
target_link_libraries(bench.apps.doctor PRIVATE didpix::media.image)
