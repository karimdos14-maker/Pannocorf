# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file LICENSE.rst or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "D:/programming/Pannocorf/build/_deps/fetch_vk_bootstrap-src")
  file(MAKE_DIRECTORY "D:/programming/Pannocorf/build/_deps/fetch_vk_bootstrap-src")
endif()
file(MAKE_DIRECTORY
  "D:/programming/Pannocorf/build/_deps/fetch_vk_bootstrap-build"
  "D:/programming/Pannocorf/build/_deps/fetch_vk_bootstrap-subbuild/fetch_vk_bootstrap-populate-prefix"
  "D:/programming/Pannocorf/build/_deps/fetch_vk_bootstrap-subbuild/fetch_vk_bootstrap-populate-prefix/tmp"
  "D:/programming/Pannocorf/build/_deps/fetch_vk_bootstrap-subbuild/fetch_vk_bootstrap-populate-prefix/src/fetch_vk_bootstrap-populate-stamp"
  "D:/programming/Pannocorf/build/_deps/fetch_vk_bootstrap-subbuild/fetch_vk_bootstrap-populate-prefix/src"
  "D:/programming/Pannocorf/build/_deps/fetch_vk_bootstrap-subbuild/fetch_vk_bootstrap-populate-prefix/src/fetch_vk_bootstrap-populate-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "D:/programming/Pannocorf/build/_deps/fetch_vk_bootstrap-subbuild/fetch_vk_bootstrap-populate-prefix/src/fetch_vk_bootstrap-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "D:/programming/Pannocorf/build/_deps/fetch_vk_bootstrap-subbuild/fetch_vk_bootstrap-populate-prefix/src/fetch_vk_bootstrap-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
