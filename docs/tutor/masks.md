# Rasterize, tile and crop a mask

[Tutorial](README.md) · [Next · Images and sensors](images.md)

Link `didpix::raster.fill`, `didpix::mask.regions` and `didpix::mask.tiles`.
A polygon lives in continuous coordinates. A run represents occupied cells
on one discrete scanline. A tile owns its part of that scanline in local
coordinates. Keep the original image origin if a later stage needs global
coordinates.

## Crop across a seam

```cpp
#include <didpix/raster/fill.hpp>
#include <didpix/mask/regions.hpp>
#include <iostream>

int main() {
    using namespace didpix;
    const geo::Ring shell{{1, 1}, {7, 1}, {7, 4}, {1, 4}};
    const geo::Polys polygons{{shell, {}}};
    const mask::Shape grid{8, 6};
    const auto runs = raster::Fill(polygons, grid, 4).runs(mask::full(grid), 3);
    const auto tiles = mask::partition(runs, {4, 3}, {4, 6});
    const auto crop = mask::extract(tiles, mask::rect(2, 1, 6, 4), {4, 3});
    std::cout << tiles.size() << ' ' << crop.spans().size() << '\n';
    return crop.occupied({3, 2}) && crop.spans().front().x1 == 4 ? 0 : 1;
}
```

Expect `4 3`. The shape occupies the six columns from 1 through 6 on three
rows. Cutting each row at X = 4 produces six fragments in four tiles.
The crop uses half-open bounds and has width 4. Joining fragments across
the seam restores one interval per row. Lower the output limit from 3 to
2 to exercise the length error. An insufficient budget must never silently
truncate a mask.

## Choose a representation

- Use [dense views](../../modules/mask/tests/dense.cpp) when the next operation
  needs every pixel. Pitched storage can leave gaps between logical rows.
- Use [runs](../../modules/mask/tests/runs.cpp) for set operations on sparse
  regions. Intervals must be sorted, disjoint and maximal. A run stores
  `{z, y, x0, x1}` with an exclusive right edge.
- Use [tile patches](../../modules/mask/tests/edit_patch.cpp) to preview a
  change and retain the inverse edit. A disk stays on one plane. A sphere
  crosses planes. The brush budget applies before overlapping stamps merge.
- Use [contours](../../modules/raster/tests/contours.cpp) to reconstruct
  boundaries. Check the [conversion audit](../../modules/raster/tests/audit.cpp)
  when pixel agreement matters. A raster cannot preserve arbitrary subpixel
  boundary detail.

For volume masks pass the depth in the shape and define both Z endpoints
of the window. Keep the physical voxel spacing separately from integer cell
indices. [Volume examples](../../modules/scene/tests/volume.cpp) show how to
retain the spatial reference.
