# Prepare images and project sensor points

[Tutorial](README.md) · [Next · Media and formats](media.md)

## Turn padded BGR pixels into model input

Link `didpix::img.prep`. The two pixels occupy six bytes. The seventh byte
is row padding. Channel indices refer to the **source** image. A channel
computes its scaled value and then adds its offset.

```cpp
#include <didpix/img/prep.hpp>
#include <array>

int main() {
    namespace t = didpix::tensor;
    namespace im = didpix::img;
    std::array<unsigned char, 7> pixels{1, 2, 3, 4, 5, 6, 99};
    const im::View image({std::as_bytes(std::span{pixels}), t::DType::u8,
                          t::Layout({1, 2, 3}, {7, 3, 1})}, im::Format::bgr);
    std::array images{image};
    std::array channels{im::Channel{2, .5f, -1}, im::Channel{0}};
    std::array<float, 4> output{};
    t::Writable dst(std::as_writable_bytes(std::span{output}), t::DType::f32,
                    t::Layout({1, 2, 1, 2}));
    im::prepare(images, dst, im::Axes::chw, channels);
    return output == std::array<float, 4>{.5f, 2, 1, 4} ? 0 : 1;
}
```

The two red values become 0.5 and 2. The blue values remain 1 and 4.
For interleaved output change the layout to `{1, 1, 2, 2}` and choose
`Axes::hwc`. The expected sequence becomes 0.5, 1, 2, 4. Use the same
geometry for [warped pixels](../../modules/img/tests/warp.cpp) and labels.
Select interpolation appropriate for the data, especially categorical masks.

## Project a LiDAR point

Link `didpix::scene.calib`. Define source units, a target camera frame and a
translation in meters. Prepare the projector once for one calibration.
Keep the source and camera calibration revisions with the measurements.

```cpp
#include <didpix/scene/calib.hpp>
#include <iostream>

int main() {
    using namespace didpix;
    scene::Optics lens{geo::Camera(10, 10, 4, 3), {10, 8}};
    geo::Pose pose({1, .001}, {2}, {}, {0, 0, 1});
    scene::Projector project(lens, pose);
    const auto hit = project({0, 0, 2000});
    if (hit.image.status != scene::Sight::visible || !hit.image.pixel) return 1;
    std::cout << hit.image.pixel->x << ' ' << hit.image.pixel->y
              << ' ' << hit.depth_m << '\n';
}
```

Expect `4 3 3`. A 2,000 mm point plus one meter along the optical axis
is three meters from the camera plane. The principal point is (4, 3).
Depth here is the signed camera Z coordinate. Euclidean range also includes the X and Y offsets.
Use `scene::project` on a span when only pixels and visibility are needed.

For a moving rig, [synchronize timestamps](../../modules/scene/tests/sync.cpp)
inside each continuous segment and resolve [calibration history](../../modules/scene/tests/calib.cpp)
at the acquisition time. Preserve missing observations. A point behind the
camera and a missing sensor require different decisions.

## Reuse a calibrated depth camera

Link `didpix::scene.depth`. A fixed camera maps each pixel to the same
unit-Z ray in every frame. Build `DepthRays` once for that calibration.
Multiplying each ray by axial depth gives XYZ in camera coordinates.

```cpp
#include <didpix/scene/depth.hpp>
#include <array>
#include <cmath>

int main() {
    using namespace didpix;
    const scene::Optics camera{geo::Camera(2, 2, 0, 0), {2, 1}};
    const scene::DepthRays rays(camera, 2);
    std::array<std::uint16_t, 2> mm{0, 1500};
    const scene::Depth frame{{1, 7, 9},
        {std::as_bytes(std::span(mm)), tensor::DType::u16, tensor::Layout({1, 2})},
        scene::Metric{.001}};
    std::array<double, 6> xyz;
    std::array<std::uint8_t, 2> valid;
    rays.unproject(frame, mask::rect(0, 0, 2, 1), {xyz, valid});
    return !valid[0] && std::isnan(xyz[0]) && valid[1] &&
           xyz[3] == .75 && xyz[4] == 0 && xyz[5] == 1.5 ? 0 : 1;
}
```

The second argument to the constructor limits the number of pixels before
allocation. Each ray stores two doubles. Prepare a new table if the lens,
intrinsics or image size changes. The caller must track the calibration
version. A crop uses absolute coordinates within the original frame.

For a single frame, use `scene::unproject_into` with the original optics.
This also works when only the requested valid pixels have invertible rays.
For raw samples, validity, metres and confidence in separate arrays, use
`scene::read_depth_into`. All output spans must be disjoint from one another
and from the input. Discard partial results after cancellation or an error.
