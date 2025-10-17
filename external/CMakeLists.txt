include(FetchContent)

set(BOOST_INCLUDE_LIBRARIES container icl pool unordered)
set(BOOST_ENABLE_CMAKE ON)
FetchContent_Declare(
  Boost
  EXCLUDE_FROM_ALL YES
  URL https://github.com/boostorg/boost/releases/download/boost-1.89.0/boost-1.89.0-cmake.tar.xz
  URL_HASH SHA256=67acec02d0d118b5de9eb441f5fb707b3a1cdd884be00ca24b9a73c995511f74
)

FetchContent_Declare(
  mdspan
  EXCLUDE_FROM_ALL YES
  GIT_REPOSITORY https://github.com/kokkos/mdspan.git
  GIT_TAG 3c1aa524617f272836a7222e69d17574ce998dd8
)

FetchContent_Declare(
  range-v3
  EXCLUDE_FROM_ALL YES
  GIT_REPOSITORY https://github.com/ericniebler/range-v3.git
  GIT_TAG ca1388fb9da8e69314dda222dc7b139ca84e092f
)

FetchContent_Declare(
  eigen
  EXCLUDE_FROM_ALL YES
  URL https://gitlab.com/libeigen/eigen/-/archive/5.0.0/eigen-5.0.0.tar.gz
  URL_HASH SHA256=315c881e19e17542a7d428c5aa37d113c89b9500d350c433797b730cd449c056
)

FetchContent_Declare(
  rapidjson
  EXCLUDE_FROM_ALL YES
  GIT_REPOSITORY https://github.com/Tencent/rapidjson.git
  GIT_TAG 24b5e7a8b27f42fa16b96fc70aade9106cf7102f
)
FetchContent_GetProperties(rapidjson)
if(NOT rapidjson_POPULATED)
  FetchContent_Populate(rapidjson)

  add_library(rapidjson INTERFACE)
  add_library(rapidjson::rapidjson ALIAS rapidjson)

  target_include_directories(rapidjson INTERFACE ${rapidjson_SOURCE_DIR}/include)
endif()

FetchContent_MakeAvailable(Boost mdspan range-v3 eigen rapidjson)