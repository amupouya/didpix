# Dataset schema recognition, field mapping, parsing, serialization, supported combinations and
# per-field losses. Never chooses a lossy substitute.
didpix_declare(fmt io data ann scene geo mask)

didpix_declare(fmt.profile)
didpix_library(fmt.profile
    HEADERS include/didpix/fmt/profile.hpp
    SOURCES src/profile.cpp
    TESTS tests/profile.cpp
)

didpix_declare(fmt.layout io.range io.reader)
didpix_library(fmt.layout
    PUBLIC io.range io.reader
    HEADERS include/didpix/fmt/layout.hpp
    SOURCES src/layout.cpp
    TESTS tests/layout.cpp
)

didpix_declare(fmt.ids data.sample ann.schema ann.object)
didpix_library(fmt.ids
    PUBLIC data.sample ann.schema ann.object
    HEADERS include/didpix/fmt/ids.hpp
    SOURCES src/ids.cpp
    TESTS tests/ids.cpp
)

didpix_declare(fmt.loss fmt.profile fmt.ids data.sample ann.object)
didpix_library(fmt.loss
    PUBLIC fmt.profile fmt.ids data.sample ann.object
    HEADERS include/didpix/fmt/loss.hpp
    SOURCES src/loss.cpp src/loss_compare.cpp
    TESTS tests/loss.cpp
)

didpix_declare(fmt.sidecar fmt.loss io.reader io.stream data.sample ann.object ann.schema)
didpix_library(fmt.sidecar
    PUBLIC fmt.loss io.reader io.stream data.sample ann.object ann.schema
    BACKEND cmake/parsers.cmake
    HEADERS include/didpix/fmt/sidecar.hpp
    SOURCES src/sidecar.cpp
    TESTS tests/sidecar.cpp
)

didpix_declare(fmt.rle mask.runs mask.dense)
didpix_library(fmt.rle
    PUBLIC mask.runs mask.dense
    HEADERS include/didpix/fmt/rle.hpp
    SOURCES src/rle.cpp src/rle_wire.cpp src/rle_wire.hpp
    TESTS tests/rle.cpp
)

didpix_declare(fmt.record io.range io.reader io.stream)
didpix_library(fmt.record
    PUBLIC io.range io.reader io.stream
    BACKEND cmake/parsers.cmake
    HEADERS include/didpix/fmt/record.hpp
    SOURCES src/record.cpp src/record_write.cpp src/record_codec.hpp
    TESTS tests/record.cpp
)

didpix_declare(fmt.yolo_txt io.reader io.stream geo.coords geo.boxes)
didpix_library(fmt.yolo_txt
    PUBLIC io.reader io.stream geo.coords geo.boxes
    HEADERS include/didpix/fmt/yolo_txt.hpp
    SOURCES src/yolo_txt.cpp src/yolo_txt_write.cpp src/yolo_txt.hpp
    TESTS tests/yolo_txt.cpp
)

didpix_declare(fmt.yolo fmt.profile fmt.layout fmt.ids fmt.loss fmt.yolo_txt io.reader io.stream data.sample ann.schema ann.object ann.shape geo.boxes geo.coords geo.obb geo.polys mask.runs)
didpix_library(fmt.yolo
    PUBLIC fmt.profile fmt.layout fmt.ids fmt.loss fmt.yolo_txt io.reader io.stream data.sample ann.schema ann.object ann.shape geo.boxes geo.coords geo.obb geo.polys mask.runs
    BACKEND cmake/parsers.cmake
    HEADERS include/didpix/fmt/yolo.hpp
    SOURCES src/yolo.cpp src/yolo_manifest.cpp src/yolo_bind.cpp src/yolo_attach.cpp src/yolo.hpp
    TESTS tests/yolo.cpp
)

didpix_declare(fmt.coco fmt.profile fmt.layout fmt.ids fmt.loss fmt.rle io.range io.reader io.stream data.sample ann.object ann.schema ann.shape geo.boxes geo.coords geo.polys mask.dense mask.runs mask.measure)
didpix_library(fmt.coco
    PUBLIC fmt.profile fmt.layout fmt.ids fmt.loss fmt.rle io.range io.reader io.stream data.sample ann.object ann.schema ann.shape geo.boxes geo.coords geo.polys mask.dense mask.runs mask.measure
    BACKEND cmake/parsers.cmake
    HEADERS include/didpix/fmt/coco.hpp
    SOURCES src/coco.cpp src/coco.hpp src/coco_json.hpp src/coco_probe.cpp src/coco_index.cpp
            src/coco_read.cpp src/coco_scan.cpp src/coco_document.cpp src/coco_attach.cpp src/coco_panoptic.cpp
            src/coco_check.cpp src/coco_write.cpp
    TESTS tests/coco.cpp tests/coco_write.cpp
)

didpix_declare(fmt.voc fmt.profile fmt.layout fmt.ids fmt.loss io.reader io.stream ann.object ann.schema ann.shape geo.boxes mask.dense mask.runs)
didpix_library(fmt.voc
    PUBLIC fmt.profile fmt.layout fmt.ids fmt.loss io.reader io.stream ann.object ann.schema ann.shape geo.boxes mask.dense mask.runs
    BACKEND cmake/parsers.cmake
    HEADERS include/didpix/fmt/voc.hpp
    SOURCES src/voc.cpp src/voc.hpp src/voc_lists.cpp src/voc_mask.cpp src/voc_xml.cpp src/voc_reader.hpp src/voc_write.cpp
    TESTS tests/voc.cpp tests/voc_mask.cpp tests/voc_lists.cpp
)

didpix_declare(fmt.labelme fmt.profile fmt.layout fmt.ids fmt.loss io.reader io.stream ann.object ann.schema ann.shape geo.boxes geo.coords geo.polys mask.dense mask.runs)
didpix_library(fmt.labelme
    PUBLIC fmt.profile fmt.layout fmt.ids fmt.loss io.reader io.stream ann.object ann.schema ann.shape geo.boxes geo.coords geo.polys mask.dense mask.runs
    BACKEND cmake/parsers.cmake
    HEADERS include/didpix/fmt/labelme.hpp
    SOURCES src/labelme.cpp src/labelme.hpp src/labelme_json.cpp src/labelme_write.cpp src/labelme_bind.cpp
    TESTS tests/labelme.cpp
)

didpix_declare(fmt.cvat fmt.profile fmt.layout fmt.ids fmt.loss fmt.rle io.reader io.stream ann.object ann.schema ann.shape ann.track ann.visibility scene.clock scene.sensor geo.boxes geo.coords geo.obb geo.polys mask.dense mask.runs)
didpix_library(fmt.cvat
    PUBLIC fmt.profile fmt.layout fmt.ids fmt.loss fmt.rle io.reader io.stream ann.object ann.schema ann.shape ann.track ann.visibility scene.clock scene.sensor geo.boxes geo.coords geo.obb geo.polys mask.dense mask.runs
    BACKEND cmake/parsers.cmake
    HEADERS include/didpix/fmt/cvat.hpp
    SOURCES src/cvat.cpp src/cvat.hpp src/cvat_read.cpp src/cvat_write.cpp src/cvat_bind.cpp src/cvat_meta.cpp
    TESTS tests/cvat.cpp tests/cvat_track.cpp
)

didpix_declare(fmt.oid fmt.profile fmt.layout fmt.ids fmt.loss io.reader io.stream ann.coverage ann.schema ann.object geo.coords geo.boxes)
didpix_library(fmt.oid
    PUBLIC fmt.profile fmt.layout fmt.ids fmt.loss io.reader io.stream ann.coverage ann.schema ann.object geo.coords geo.boxes
    BACKEND cmake/parsers.cmake
    HEADERS include/didpix/fmt/oid.hpp
    SOURCES src/oid.cpp src/oid_csv.cpp src/oid_join.cpp src/oid_tree.cpp
    TESTS tests/oid.cpp
)

didpix_declare(fmt.tf fmt.profile fmt.layout fmt.loss fmt.record io.reader io.stream data.sample geo.boxes geo.coords)
didpix_library(fmt.tf
    PUBLIC fmt.profile fmt.layout fmt.loss fmt.record io.reader io.stream data.sample geo.boxes geo.coords
    BACKEND cmake/parsers.cmake
    HEADERS include/didpix/fmt/tf.hpp
    SOURCES src/tf.cpp src/tf_wire.cpp src/tf_schema.cpp src/tf.hpp
    TESTS tests/tf.cpp
)

didpix_declare(fmt.custom fmt.profile fmt.loss io.reader io.stream data.sample geo.boxes)
didpix_library(fmt.custom
    PUBLIC fmt.profile fmt.loss io.reader io.stream data.sample geo.boxes
    BACKEND cmake/parsers.cmake
    HEADERS include/didpix/fmt/custom.hpp
    SOURCES src/custom.cpp src/custom.hpp src/custom_json.cpp src/custom_csv.cpp src/custom_rows.cpp
    TESTS tests/custom.cpp tests/custom_rows.cpp
)

didpix_declare(fmt.kitti fmt.profile fmt.layout fmt.loss io.reader io.stream geo.boxes geo.coords geo.cuboids geo.frames)
didpix_library(fmt.kitti
    PUBLIC fmt.profile fmt.layout fmt.loss io.reader io.stream geo.boxes geo.coords geo.cuboids geo.frames
    HEADERS include/didpix/fmt/kitti.hpp
    SOURCES src/kitti.cpp src/kitti.hpp src/kitti_text.cpp src/kitti_calib.cpp
    TESTS tests/kitti.cpp
)

didpix_declare(fmt.nus fmt.profile fmt.layout fmt.loss io.reader io.stream data.sample geo.coords geo.frames geo.cuboids)
didpix_library(fmt.nus
    PUBLIC fmt.profile fmt.layout fmt.loss io.reader io.stream data.sample geo.coords geo.frames geo.cuboids
    BACKEND cmake/parsers.cmake
    HEADERS include/didpix/fmt/nus.hpp
    SOURCES src/nus.cpp src/nus.hpp src/nus_json.cpp src/nus_links.cpp src/nus_write.cpp
    TESTS tests/nus.cpp tests/nus_links.cpp
)

didpix_declare(fmt.openlabel fmt.profile fmt.loss io.reader io.stream geo.coords geo.boxes geo.obb geo.frames geo.cuboids)
didpix_library(fmt.openlabel
    PUBLIC fmt.profile fmt.loss io.reader io.stream geo.coords geo.boxes geo.obb geo.frames geo.cuboids
    BACKEND cmake/parsers.cmake
    HEADERS include/didpix/fmt/openlabel.hpp
    SOURCES src/openlabel.cpp src/openlabel.hpp src/openlabel_schema.cpp src/openlabel_data.cpp src/openlabel_pose.cpp src/openlabel_write.cpp
    TESTS tests/openlabel.cpp tests/openlabel_pose.cpp
)
