#!/bin/bash

FIRST_ARG="$0"       # bash script name
SECOND_ARG="$1"      # operations (build/run/delete)
THIRD_ARG="$2"       # docker image versions
FOURTH_ARG="$3"      # compiler tag

COMPILERS=("gcc" "gcc-arm")
OPERATIONS=("build" "run" "list" "remove")
VERSIONS=("8" "9" "10" "11" "12" "13" "14" "15")
 
# Make sure that script is being executing as root
if [ $UID != 0 ]; then
   echo "Root just runs this script. Current UID:$UID"
   exit 1
fi
 
# Raise an usage error message and then exit the script
usage_error()
{
   echo "Usage: ${FIRST_ARG} [OPERATION] [IMAGE_VERSION]"
   echo ""
   echo "'airformat' attribute plugin testing script"
   echo "   OPERATION            build/run/list/remove"
   echo "   IMAGE_VERSION        10/10.5/11/11.5/12/12.5/13"
   echo "                        /latest/all"
   echo ""
   echo "This script was written for testing 'airformat'" 
   echo "attribute plugin using Docker tools. This plugin"
   echo "will be tested with major different compiler" 
   echo "versions that current are supported by Docker Hub."
   exit 1
}

# Check the command line arguments to detect the wrong usage
check_command_line_arguments()
{
   local found_second_arg="false"
   local found_third_arg="false"

   for operation in "${OPERATIONS[@]}"; do 
      if [ "${operation}" == "${SECOND_ARG}" ]; then
         found_second_arg="true"
      fi
   done

   for version in "${VERSIONS[@]}"; do
      if [ "${THIRD_ARG}" == "${version}" ] ||
         [ "${THIRD_ARG}" == "all" ]; then
         found_third_arg="true"
      fi
   done

   if [ "${found_second_arg}" == "false" ] || 
      [ "${found_third_arg}" == "false" ]; then
      usage_error
   fi

   return 0
}
 
# Build the plugin images with specific or all versions
build_docker_images()
{
   local plugin_name=""

   if [ "${THIRD_ARG}" == "all" ]; then
      for version in "${VERSIONS[@]}"; do
         plugin_name="plugin-gcc-${version}"  # docker image name
         docker build -t "${plugin_name}" --build-arg GCC_VERSION="${version}" .
         echo ""
      done
   else
      plugin_name="plugin-gcc-${THIRD_ARG}"
      docker build -t "${plugin_name}" --build-arg GCC_VERSION="${THIRD_ARG}" .
   fi
 
   return 0
}
 
# Run the built plugin images with specific or all versions
run_docker_images()
{
   local plugin_name=""

   if [ "${THIRD_ARG}" == "all" ]; then
      for version in "${VERSIONS[@]}"; do
         plugin_name="plugin-gcc-${version}"  # docker image name
         docker run "${plugin_name}"
         echo ""
      done
   else
      plugin_name="plugin-gcc-${THIRD_ARG}"
      docker run "${plugin_name}"
   fi

   return 0
}

# List the currently built plugin images with specifier version
list_docker_images()
{
   local entity=""
   local plugin_name=""

   echo "REPOSITORY          TAG       IMAGE ID       CREATED             SIZE"
   if [ "${THIRD_ARG}" == "all" ]; then
      entity=$(docker images | grep plugin-gcc-* > .txt)
      cat .txt
   else
      plugin_name="plugin-gcc-${THIRD_ARG}"
      entity=$(docker images | grep "${plugin_name}" > .txt)
      cat .txt
   fi
   rm -rf .txt

   return 0
}

# Remove the plugin images that has specific or all versions
remove_docker_images()
{
   local plugin_name=""

   if [ "${THIRD_ARG}" == "all" ]; then
      for version in "${VERSIONS[@]}"; do
         plugin_name="plugin-gcc-${version}"  # docker image name
         docker rmi -f "${plugin_name}"
      done
   else
      plugin_name="plugin-gcc-${THIRD_ARG}"
      docker rmi -f "${plugin_name}"
   fi

   return 0
}

check_command_line_arguments

case "${SECOND_ARG}" in
   build)
      build_docker_images ;;     # build the plugin images
   run)
      run_docker_images ;;       # run the built images
   list)
      list_docker_images ;;      # list the current images
   remove)
      remove_docker_images ;;    # remove the specific images
esac

exit 0
