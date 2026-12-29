# Annotator | Apply a checked gesture, undo or redo edits and prepare a revision for the host.
didpix_declare(apps.annotator data media ann scene geo mask raster img)

didpix_library(apps.annotator
    PUBLIC
        data.sample ann.schema ann.object ann.coverage ann.shape ann.visibility
        ann.track ann.edit ann.revision geo.maps geo.boxes geo.obb geo.polys
        geo.cuboids geo.camera scene.calib mask.edit mask.tiles mask.components
        media.time media.tiff img.view
    PRIVATE
        mask.ops raster.fill raster.contours
    HEADERS
        include/didpix/apps/annotator/draft.hpp
        include/didpix/apps/annotator/edit.hpp
        include/didpix/apps/annotator/spatial.hpp
        include/didpix/apps/annotator/track.hpp
        include/didpix/apps/annotator/tiles.hpp
        include/didpix/apps/annotator/brush.hpp
        include/didpix/apps/annotator/pose.hpp
        include/didpix/apps/annotator/polys.hpp
        include/didpix/apps/annotator/boxes.hpp
        include/didpix/apps/annotator/labels.hpp
        include/didpix/apps/annotator/schema.hpp
        include/didpix/apps/annotator/gallery.hpp
        include/didpix/apps/annotator.hpp
        include/didpix/apps/annotator/view.hpp
    SOURCES
        src/draft.cpp
        src/edit.cpp
        src/spatial.cpp
        src/track.cpp
        src/tiles.cpp
        src/brush.cpp
        src/pose.cpp
        src/polys.cpp
        src/boxes.cpp
        src/labels.cpp
        src/schema.cpp
        src/gallery.cpp
        src/view.cpp
    TESTS
        tests/draft.cpp
        tests/edit.cpp
        tests/spatial.cpp
        tests/track.cpp
        tests/tiles.cpp
        tests/brush.cpp
        tests/pose.cpp
        tests/polys.cpp
        tests/boxes.cpp
        tests/labels.cpp
        tests/schema.cpp
        tests/gallery.cpp
        tests/view.cpp
)
