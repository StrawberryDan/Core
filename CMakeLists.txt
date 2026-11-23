cmake_minimum_required(VERSION 3.20)
project(StrawberryCore)
enable_testing()
include(FetchContent)
include(ExternalProject)


if (PROJECT_IS_TOP_LEVEL)
  FetchContent_Declare(StrawberryConfig
    GIT_REPOSITORY "https://github.com/StrawberryDan/Config.git"
    GIT_TAG "main")
  FetchContent_MakeAvailable(StrawberryConfig)
  include(StrawberryConfig)
endif ()


if (NOT TARGET StrawberryCore)
  option(STRAWBERRY_CORE_ENABLE_ASSERTIONS "" OFF)
  option(STRAWBERRY_CORE_ASSERTIONS_FATAL "" OFF)
  option(STRAWBERRY_CORE_ENABLE_LOGGING_STACKTRACE "" OFF)
  option(STRAWBERRY_CORE_ENABLE_LOGGING_TIMESTAMPS "" OFF)


  if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(STRAWBERRY_CORE_ENABLE_ASSERTIONS ON)
  endif()


  FetchContent_Declare(FMT
    EXCLUDE_FROM_ALL
    GIT_REPOSITORY "https://github.com/fmtlib/fmt.git"
    GIT_TAG "11.1.4")
  FetchContent_MakeAvailable(FMT)

  FetchContent_Declare(JSON
    EXCLUDE_FROM_ALL
    GIT_REPOSITORY "https://github.com/nlohmann/json.git"
    GIT_TAG "v3.11.3")
  FetchContent_MakeAvailable(JSON)

  FetchContent_Declare(STB
    EXCLUDE_FROM_ALL
    GIT_REPOSITORY "https://github.com/nothings/stb.git"
    CONFIGURE_COMMAND ""
    BUILD_COMMAND ""
    INSTALL_COMMAND ""
  )
  FetchContent_MakeAvailable(STB)
  FetchContent_GetProperties(STB
    SOURCE_DIR STB_SOURCE_DIR)


  option(TRACY_ENABLE "" OFF)
  option(TRACY_ON_DEMAND "" ${TRACY_ENABLE})
  FetchContent_Declare(
    tracy
    GIT_REPOSITORY "https://github.com/wolfpld/tracy.git"
    GIT_TAG "v0.13.1"
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
  )
  FetchContent_MakeAvailable(tracy)
  FetchContent_GetProperties(tracy
    SOURCE_DIR TRACY_SRC_DIR)

  FetchContent_Declare(
    canvas_ity
    GIT_REPOSITORY "https://github.com/a-e-k/canvas_ity.git"
    GIT_TAG "main"
  )
  FetchContent_MakeAvailable(canvas_ity)
  FetchContent_GetProperties(canvas_ity SOURCE_DIR CANVAS_ITY_SOURCE_DIR)


  add_library(CanvasIty STATIC
    src/Strawberry/Core/Util/STBImplementations.cpp)
  target_include_directories(CanvasIty PUBLIC ${STB_SOURCE_DIR})

  new_strawberry_library(NAME StrawberryCore SOURCE
    src/Strawberry/Core/Assert.hpp
    src/Strawberry/Core/Error.cpp
    src/Strawberry/Core/Error.hpp
    src/Strawberry/Core/IO/Base64.cpp
    src/Strawberry/Core/IO/Base64.hpp
    src/Strawberry/Core/IO/Broadcaster.hpp
    src/Strawberry/Core/IO/ByteBuffer.hpp
    src/Strawberry/Core/IO/CallbackChannelReceiver.hpp
    src/Strawberry/Core/IO/CallbackReceiver.hpp
    src/Strawberry/Core/IO/ChannelBroadcaster.hpp
    src/Strawberry/Core/IO/ChannelReceiver.hpp
    src/Strawberry/Core/IO/DynamicByteBuffer.cpp
    src/Strawberry/Core/IO/DynamicByteBuffer.hpp
    src/Strawberry/Core/IO/Endian.hpp
    src/Strawberry/Core/IO/Error.hpp
    src/Strawberry/Core/IO/Logging.cpp
    src/Strawberry/Core/IO/Process.cpp
    src/Strawberry/Core/IO/Process.hpp
    src/Strawberry/Core/IO/Receiver.hpp
    src/Strawberry/Core/Markers.cpp
    src/Strawberry/Core/Markers.hpp
    src/Strawberry/Core/Math/Checked.hpp
    src/Strawberry/Core/Math/Clamped.hpp
    src/Strawberry/Core/Math/Geometry/AABB.hpp
    src/Strawberry/Core/Math/Geometry/ConvexPolygon.hpp
    src/Strawberry/Core/Math/Geometry/Intersection.hpp
    src/Strawberry/Core/Math/Geometry/Line.hpp
    src/Strawberry/Core/Math/Geometry/LineSegment.hpp
    src/Strawberry/Core/Math/Geometry/MTV.hpp
    src/Strawberry/Core/Math/Geometry/Plane.hpp
    src/Strawberry/Core/Math/Geometry/PointSet.hpp
    src/Strawberry/Core/Math/Geometry/Polygon.hpp
    src/Strawberry/Core/Math/Geometry/Ray.hpp
    src/Strawberry/Core/Math/Geometry/Shape.hpp
    src/Strawberry/Core/Math/Geometry/Simplex.hpp
    src/Strawberry/Core/Math/Geometry/Sphere.hpp
    src/Strawberry/Core/Math/Geometry/Transformation.hpp
    src/Strawberry/Core/Math/Graph/Delauney.hpp
    src/Strawberry/Core/Math/Graph/Graph.hpp
    src/Strawberry/Core/Math/Graph/GraphWalker.hpp
    src/Strawberry/Core/Math/Graph/Tree.hpp
    src/Strawberry/Core/Math/Graph/TreeWalker.hpp
    src/Strawberry/Core/Math/Graph/Voronoi.hpp
    src/Strawberry/Core/Math/Math.hpp
    src/Strawberry/Core/Math/Math.inl
    src/Strawberry/Core/Math/Matrix.hpp
    src/Strawberry/Core/Math/Noise/Adapters.hpp
    src/Strawberry/Core/Math/Noise/Linear.cpp
    src/Strawberry/Core/Math/Noise/Linear.hpp
    src/Strawberry/Core/Math/Noise/Perlin.cpp
    src/Strawberry/Core/Math/Noise/Perlin.hpp
    src/Strawberry/Core/Math/Noise/SmoothLinear.cpp
    src/Strawberry/Core/Math/Noise/SmoothLinear.hpp
    src/Strawberry/Core/Math/Periodic.hpp
    src/Strawberry/Core/Math/Rational.hpp
    src/Strawberry/Core/Math/Transformations.hpp
    src/Strawberry/Core/Math/Units.hpp
    src/Strawberry/Core/Math/Vector.hpp
    src/Strawberry/Core/Sync/ConditionVariable.cpp
    src/Strawberry/Core/Sync/ConditionVariable.hpp
    src/Strawberry/Core/Sync/Mutex.hpp
    src/Strawberry/Core/Sync/ProducerConsumerQueue.hpp
    src/Strawberry/Core/Sync/Spinlock.cpp
    src/Strawberry/Core/Sync/Spinlock.hpp
    src/Strawberry/Core/Thread/RepeatingTask.hpp
    src/Strawberry/Core/Thread/ThreadPool.cpp
    src/Strawberry/Core/Thread/ThreadPool.hpp
    src/Strawberry/Core/Thread/Worker.cpp
    src/Strawberry/Core/Thread/Worker.hpp
    src/Strawberry/Core/Traits.hpp
    src/Strawberry/Core/Types/Date.cpp
    src/Strawberry/Core/Types/Date.hpp
    src/Strawberry/Core/Types/NullValue.hpp
    src/Strawberry/Core/Types/Optional.hpp
    src/Strawberry/Core/Types/Overload.hpp
    src/Strawberry/Core/Types/ReflexivePointer.hpp
    src/Strawberry/Core/Types/Result.hpp
    src/Strawberry/Core/Types/TypeSet.hpp
    src/Strawberry/Core/Types/ValOrPtr.hpp
    src/Strawberry/Core/Types/Variant.hpp
    src/Strawberry/Core/UTF.cpp
    src/Strawberry/Core/UTF.hpp
    src/Strawberry/Core/Util/Alloc.hpp
    src/Strawberry/Core/Util/Allocator.hpp
    src/Strawberry/Core/Util/CanvasItyImplementation.cpp
    src/Strawberry/Core/Util/IDPool.hpp
    src/Strawberry/Core/Util/Image.hpp
    src/Strawberry/Core/Util/Image.inl
    src/Strawberry/Core/Util/Ranges.hpp
    src/Strawberry/Core/Util/Strings.hpp
  )

  if (${STRAWBERRY_CORE_ENABLE_ASSERTIONS})
    target_compile_definitions(StrawberryCore PUBLIC "STRAWBERRY_CORE_ENABLE_ASSERTIONS=1")
  endif()

  if (${STRAWBERRY_CORE_ASSERTIONS_FATAL})
    target_compile_definitions(StrawberryCore PUBLIC "STRAWBERRY_CORE_ENABLE_ASSERTIONS=1")
  endif()

  if (${STRAWBERRY_CORE_ENABLE_LOGGING_STACKTRACE})
    target_compile_definitions(StrawberryCore PUBLIC "STRAWBERRY_CORE_ENABLE_LOGGING_STACKTRACE=1")
  endif ()

  if (${STRAWBERRY_CORE_ENABLE_LOGGING_TIMESTAMPS})
    target_compile_definitions(StrawberryCore PUBLIC "STRAWBERRY_CORE_ENABLE_LOGGING_TIMESTAMPS=1")
  endif ()

  target_include_directories(StrawberryCore
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src
    PUBLIC ${STB_SOURCE_DIR}
    PUBLIC ${CANVAS_ITY_SOURCE_DIR}/src)
  target_link_libraries(StrawberryCore PUBLIC CanvasIty nlohmann_json::nlohmann_json fmt::fmt-header-only)
  if (${STRAWBERRY_CORE_ENABLE_LOGGING_STACKTRACE})
    target_link_libraries(StrawberryCore PUBLIC stdc++exp)
  endif ()

  if (${TRACY_ENABLE})
    target_link_libraries(StrawberryCore PUBLIC TracyClient)
    if (${CMAKE_CXX_COMPILER_ID} STREQUAL "GNU")
      target_compile_options(StrawberryCore PUBLIC "-fno-omit-frame-pointer")
    endif ()
  endif ()
  target_precompile_headers(StrawberryCore PUBLIC ${TRACY_SRC_DIR}/public/tracy/Tracy.hpp)


  new_strawberry_tests(NAME "StrawberryCore" TESTS
    test/AABB.cpp
    test/Base64.cpp
    test/ChannelBroadcaster.cpp
    test/Checked.cpp
    test/ClampedNumbers.cpp
    test/Delauney.cpp
    test/DynamicByteBuffer.cpp
    test/Graph.cpp
    test/GraphRelaxation.cpp
    test/GraphWalker.cpp
    test/Line.cpp
    test/Matrices.cpp
    test/Noise.cpp
    test/Optional.cpp
    test/PeriodicNumbers.cpp
    test/Plane.cpp
    test/ProducerConsumer.cpp
    test/Ray.cpp
    test/Simplex.cpp
    test/Sphere.cpp
    test/Tree.cpp
    test/TypeSets.cpp
    test/UTF.cpp
    test/Variants.cpp
    test/Vectors.cpp
    test/Voronoi.cpp
  )


  # Setup LLDB for type summaries
  set(STRAWBERRY_CORE_TYPE_FORMATTERS ${CMAKE_CURRENT_SOURCE_DIR}/share/TypeRenderers.py)
  configure_file(${CMAKE_CURRENT_SOURCE_DIR}/share/.lldbinit.template ${CMAKE_CURRENT_SOURCE_DIR}/.lldbinit)
endif ()
