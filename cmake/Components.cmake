include("${CMAKE_CURRENT_LIST_DIR}/Boundaries.cmake")

# Declare an ownership boundary, not a build target. Providers must be declared
# first, so even a cycle of static libraries fails before generation.
function(didpix_declare name)
    get_property(known GLOBAL PROPERTY DIDPIX_OWNERS)
    if(name IN_LIST known)
        message(FATAL_ERROR "Duplicate component: ${name}")
    endif()
    # Optional app targets can narrow their immediate parent's permission list.
    # A domain permission admits its families. A family never grants its domain.
    if(name MATCHES "^apps[.].+[.][^.]+$")
        string(REGEX REPLACE "[.][^.]+$" "" parent_app "${name}")
        if(NOT parent_app IN_LIST known)
            message(FATAL_ERROR "Missing app parent: ${parent_app}")
        endif()
        get_property(ceiling GLOBAL PROPERTY "${parent_app}_allowed")
        foreach(dep IN LISTS ARGN)
            string(REGEX REPLACE "[.].*$" "" domain "${dep}")
            if(NOT dep IN_LIST ceiling AND NOT domain IN_LIST ceiling)
                message(FATAL_ERROR "Outside app permissions: ${name} -> ${dep}")
            endif()
        endforeach()
    endif()

    # Model execution stays independent of pipelines, annotations and prediction.
    if(name MATCHES "^model($|[.])")
        set(edges_model io tensor)
        set(edges_model.signature tensor.layout)
        set(edges_model.meta io.reader io.range)
        set(edges_model.graph model.signature model.meta tensor.layout io.reader)
        set(edges_model.inspect model.graph model.signature tensor.layout)
        set(edges_model.compat model.graph model.meta model.signature tensor.layout)
        set(edges_model.backend
            model.compat model.graph model.meta tensor.view tensor.layout io.reader tensor.cuda)
        set(edges_model.session
            model.backend model.signature model.meta model.graph model.compat tensor.view io.reader)
        set(edges_model.bind model.signature tensor.view tensor.layout)
        set(edges_model.run
            model.session model.bind model.backend tensor.view io.reader model.graph model.meta
            tensor.layout)
        set(edges_model.batch
            model.run model.bind model.session tensor.view tensor.slice tensor.layout model.graph
            model.meta model.backend io.reader)
        set(edges_model.cuda
            model.session model.backend model.bind tensor.cuda model.signature tensor.layout
            tensor.view model.graph model.meta io.reader)
        set(allowed_model_edges ${edges_${name}})
    endif()
    # Keep dataset consumers independent of application and storage targets.
    if(name MATCHES "^data($|[.])")
        set(edges_data ann scene)
        set(edges_data.sample ann.object ann.schema ann.coverage scene.sensor scene.clock)
        set(edges_data.snapshot data.sample)
        set(edges_data.select data.sample data.snapshot)
        set(edges_data.group data.sample)
        set(edges_data.lineage data.sample)
        set(edges_data.split data.sample data.group data.lineage)
        set(edges_data.stats data.sample data.snapshot data.select)
        set(edges_data.diff data.sample data.snapshot)
        set(edges_data.change data.sample data.snapshot data.group data.lineage data.split data.diff)
        set(allowed_data_edges ${edges_${name}})
    endif()
    # Format profiles consume shared contracts. No adapter owns another.
    if(name MATCHES "^fmt($|[.])")
        set(edges_fmt io data ann scene geo mask)
        set(edges_fmt.profile "")
        set(edges_fmt.layout io.range io.reader)
        set(edges_fmt.ids data.sample ann.schema ann.object)
        set(edges_fmt.loss fmt.profile fmt.ids data.sample ann.object)
        set(edges_fmt.sidecar fmt.loss io.reader io.stream data.sample ann.object ann.schema)
        set(edges_fmt.rle mask.runs mask.dense)
        set(edges_fmt.record io.range io.reader io.stream)
        set(edges_fmt.yolo_txt io.reader io.stream geo.coords geo.boxes)
        set(edges_fmt.yolo fmt.profile fmt.layout fmt.ids fmt.loss fmt.yolo_txt io.reader io.stream data.sample ann.schema ann.object ann.shape geo.boxes geo.coords geo.obb geo.polys mask.runs)
        set(edges_fmt.coco fmt.profile fmt.layout fmt.ids fmt.loss fmt.rle io.range io.reader io.stream data.sample ann.object ann.schema ann.shape geo.boxes geo.coords geo.polys mask.dense mask.runs mask.measure)
        set(edges_fmt.voc fmt.profile fmt.layout fmt.ids fmt.loss io.reader io.stream ann.object ann.schema ann.shape geo.boxes mask.dense mask.runs)
        set(edges_fmt.labelme fmt.profile fmt.layout fmt.ids fmt.loss io.reader io.stream ann.object ann.schema ann.shape geo.boxes geo.coords geo.polys mask.dense mask.runs)
        set(edges_fmt.cvat fmt.profile fmt.layout fmt.ids fmt.loss fmt.rle io.reader io.stream ann.object ann.schema ann.shape ann.track ann.visibility scene.clock scene.sensor geo.boxes geo.coords geo.obb geo.polys mask.dense mask.runs)
        set(edges_fmt.oid fmt.profile fmt.layout fmt.ids fmt.loss io.reader io.stream ann.coverage ann.schema ann.object geo.coords geo.boxes)
        set(edges_fmt.tf fmt.profile fmt.layout fmt.loss fmt.record io.reader io.stream data.sample geo.boxes geo.coords)
        set(edges_fmt.custom fmt.profile fmt.loss io.reader io.stream data.sample geo.boxes)
        set(edges_fmt.kitti fmt.profile fmt.layout fmt.loss io.reader io.stream geo.boxes geo.coords geo.cuboids geo.frames)
        set(edges_fmt.nus fmt.profile fmt.layout fmt.loss io.reader io.stream data.sample geo.coords geo.frames geo.cuboids)
        set(edges_fmt.openlabel fmt.profile fmt.loss io.reader io.stream geo.coords geo.boxes geo.obb geo.frames geo.cuboids)
        set(allowed_fmt_edges ${edges_${name}})
    endif()
    # The pipeline may use only its declared providers. Pure graph and sampling
    # code must also build without any other DidPix component.
    if(name MATCHES "^pipe($|[.])")
        set(edges_pipe buf tensor geo mask raster img scene ann)
        set(edges_pipe.graph "")
        set(edges_pipe.sample "")
        set(edges_pipe.map geo.coords geo.maps geo.frames geo.boxes)
        set(edges_pipe.image
            pipe.map img.view img.warp img.color img.tone img.filter img.edge img.morph img.hist
            img.blend img.prep tensor.layout tensor.view tensor.cast tensor.quant mask.runs
            geo.maps geo.boxes)
        set(edges_pipe.spatial
            buf pipe.map scene.clock scene.sensor scene.attr scene.sync scene.calib scene.cloud
            scene.depth scene.mesh scene.volume geo.frames geo.coords geo.grid geo.mesh
            geo.cuboids geo.warp geo.maps geo.camera mask.dense tensor.view tensor.layout)
        set(edges_pipe.labels
            pipe.map ann.shape ann.object ann.schema ann.policy ann.track geo.boxes geo.coords
            geo.obb geo.maps geo.polys geo.warp geo.paths geo.frames geo.cuboids mask.dense
            mask.runs mask.measure mask.regions raster.fill raster.contours)
        set(edges_pipe.plan pipe.graph)
        set(edges_pipe.trace pipe.graph pipe.map)
        set(edges_pipe.replay pipe.graph pipe.sample)
        set(edges_pipe.run
            pipe.graph pipe.sample pipe.map pipe.image pipe.spatial pipe.labels pipe.plan
            pipe.trace pipe.replay img.view img.warp tensor.layout tensor.view geo.coords
            geo.cuboids ann.policy)
        set(edges_pipe.batch pipe.run)
        set(allowed_pipe_edges ${edges_${name}})
    endif()
    foreach(dep IN LISTS ARGN)
        if(NOT dep IN_LIST known)
            message(FATAL_ERROR "Unknown or cyclic dependency: ${name} -> ${dep}")
        endif()
        if(dep MATCHES "^apps[.]" OR
           (name MATCHES "^eval($|[.])" AND NOT dep MATCHES "^((ann|geo|mask|scene)($|[.])|eval[.])") OR
           (name MATCHES "^predict($|[.])" AND NOT dep MATCHES "^((model|pipe|tensor|img|scene|geo|mask|ann)($|[.])|predict[.])") OR
           (name MATCHES "^model($|[.])" AND NOT dep IN_LIST allowed_model_edges) OR
           (name MATCHES "^pipe($|[.])" AND NOT dep IN_LIST allowed_pipe_edges) OR
           (name MATCHES "^fmt($|[.])" AND NOT dep IN_LIST allowed_fmt_edges) OR
           (name MATCHES "^data($|[.])" AND NOT dep IN_LIST allowed_data_edges) OR
           (name MATCHES "^media($|[.])" AND NOT dep MATCHES "^(buf$|io($|[.])|tensor($|[.])|scene($|[.])|img($|[.])|media[.])") OR
           name STREQUAL "ann.attr" OR
           (name MATCHES "^ann($|[.])" AND NOT dep MATCHES "^(geo($|[.])|mask($|[.])|scene($|[.])|ann[.])") OR
           (name MATCHES "^scene($|[.])" AND NOT dep MATCHES "^(buf$|tensor($|[.])|geo($|[.])|mask($|[.])|scene[.])") OR
           (name MATCHES "^io($|[.])" AND NOT dep MATCHES "^(buf$|io[.])") OR
           (name MATCHES "^img($|[.])" AND NOT dep MATCHES "^(buf$|tensor($|[.])|geo($|[.])|mask($|[.])|img[.])") OR
           (name MATCHES "^tensor($|[.])" AND NOT dep MATCHES "^(buf$|tensor[.])") OR
           (name MATCHES "^raster($|[.])" AND NOT dep MATCHES "^(buf$|geo($|[.])|mask($|[.])|raster[.])") OR
           (name MATCHES "^geo[.]" AND NOT dep MATCHES "^(buf$|geo[.])") OR
           (name MATCHES "^mask($|[.])" AND NOT dep MATCHES "^(buf$|mask[.])"))
            message(FATAL_ERROR "Invalid dependency direction: ${name} -> ${dep}")
        endif()
    endforeach()
    set_property(GLOBAL APPEND PROPERTY DIDPIX_OWNERS "${name}")
    set_property(GLOBAL PROPERTY "${name}_allowed" "${ARGN}")
    set_property(GLOBAL PROPERTY "${name}_root" "${CMAKE_CURRENT_SOURCE_DIR}")
endfunction()

# Only implemented components call this. A group permission (geo) must be
# narrowed to specific providers (e.g. geo.boxes) in the actual link list.
function(didpix_library name)
    cmake_parse_arguments(PARSE_ARGV 1 lib "" "BACKEND" "SOURCES;HEADERS;PUBLIC;PRIVATE;TESTS")
    get_property(root GLOBAL PROPERTY "${name}_root")
    get_property(allowed GLOBAL PROPERTY "${name}_allowed")
    get_property(existing GLOBAL PROPERTY "${name}_SOURCES")
    if(existing OR NOT root STREQUAL CMAKE_CURRENT_SOURCE_DIR OR NOT lib_SOURCES OR lib_UNPARSED_ARGUMENTS)
        message(FATAL_ERROR "Invalid source declaration for ${name}")
    endif()
    foreach(dep IN LISTS lib_PUBLIC lib_PRIVATE)
        string(REGEX REPLACE "[.].*$" "" domain "${dep}")
        get_property(ready GLOBAL PROPERTY "${dep}_SOURCES")
        if(NOT ready OR NOT (dep IN_LIST allowed OR domain IN_LIST allowed))
            message(FATAL_ERROR "Undeclared or unavailable dependency: ${name} -> ${dep}")
        endif()
    endforeach()
    foreach(file IN LISTS lib_SOURCES lib_HEADERS lib_TESTS)
        file(REAL_PATH "${root}/${file}" path)
        get_property(owner GLOBAL PROPERTY "DIDPIX_FILE_${path}")
        if(owner)
            message(FATAL_ERROR "Duplicate file owner: ${file} in ${owner} and ${name}")
        endif()
        set_property(GLOBAL PROPERTY "DIDPIX_FILE_${path}" "${name}")
    endforeach()
    foreach(key SOURCES HEADERS PUBLIC PRIVATE TESTS BACKEND)
        set_property(GLOBAL PROPERTY "${name}_${key}" "${lib_${key}}")
    endforeach()
endfunction()

function(didpix_build)
    get_property(owners GLOBAL PROPERTY DIDPIX_OWNERS)
    set(wanted ${DIDPIX_COMPONENTS})
    # A domain selection builds its families, without an umbrella link edge.
    foreach(domain geo mask raster tensor img io scene ann data media fmt pipe model predict eval)
        if(domain IN_LIST wanted)
            list(REMOVE_ITEM wanted ${domain})
            set(families ${owners})
            list(FILTER families INCLUDE REGEX "^${domain}[.]")
            list(APPEND wanted ${families})
        endif()
    endforeach()
    if(NOT wanted)
        foreach(name IN LISTS owners)
            get_property(sources GLOBAL PROPERTY "${name}_SOURCES")
            if(sources)
                list(APPEND wanted "${name}")
            endif()
        endforeach()
    endif()

    # Each edge points to an earlier entry. A reverse pass finds the closure.
    set(reverse ${owners})
    list(REVERSE reverse)
    foreach(name IN LISTS reverse)
        if(name IN_LIST wanted)
            foreach(scope PUBLIC PRIVATE)
                get_property(deps GLOBAL PROPERTY "${name}_${scope}")
                list(APPEND wanted ${deps})
            endforeach()
        endif()
    endforeach()
    foreach(name IN LISTS wanted)
        get_property(sources GLOBAL PROPERTY "${name}_SOURCES")
        if(NOT sources)
            message(FATAL_ERROR "No implementation registered for ${name}")
        endif()
    endforeach()
    foreach(name IN LISTS owners)
        if(NOT name IN_LIST wanted)
            continue()
        endif()
        foreach(key root SOURCES HEADERS PUBLIC PRIVATE TESTS BACKEND)
            get_property(${key} GLOBAL PROPERTY "${name}_${key}")
        endforeach()
        foreach(file IN LISTS SOURCES HEADERS TESTS)
            didpix_check_includes("${name}" "${root}" "${file}")
        endforeach()
        list(TRANSFORM SOURCES PREPEND "${root}/")
        list(TRANSFORM HEADERS PREPEND "${root}/")
        add_library(didpix_${name} STATIC ${SOURCES})
        add_library(didpix::${name} ALIAS didpix_${name})
        target_compile_features(didpix_${name} PUBLIC cxx_std_20)
        if(HEADERS)
            target_sources(didpix_${name} PUBLIC FILE_SET HEADERS
                BASE_DIRS "${root}/include" FILES ${HEADERS})
            if(DIDPIX_BUILD_TESTS)
                set_property(TARGET didpix_${name} PROPERTY VERIFY_INTERFACE_HEADER_SETS ON)
            endif()
        endif()
        foreach(scope PUBLIC PRIVATE)
            foreach(dep IN LISTS ${scope})
                target_link_libraries(didpix_${name} ${scope} didpix::${dep})
            endforeach()
        endforeach()
        # Configure a private backend only for an owner in the selected closure.
        if(BACKEND)
            include("${root}/${BACKEND}")
        endif()
        if(DIDPIX_BUILD_TESTS AND TESTS)
            list(TRANSFORM TESTS PREPEND "${root}/")
            didpix_tests(${name} ${TESTS})
        endif()
    endforeach()
    cmake_language(DEFER CALL didpix_verify_links)
endfunction()
