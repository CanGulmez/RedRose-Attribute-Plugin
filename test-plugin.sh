#!/bin/bash

FIRST_ARG="$0"       # bash script name
SECOND_ARG="$1"      # operations type
THIRD_ARG="$2"       # architecture name
FOURTH_ARG="$3"      # architecture version

OPERATIONS=("build" "run" "list" "remove")
ARCHS=("armhf" "aarch64" "riscv64" "native")
VERSIONS=("10" "11" "12" "13" "14")
 

if [ $UID != 0 ]; then
   echo "Make sure that script is being executing as root (UID=$UID)"
   echo "Exit with status 1"
   exit 1
fi
 
usage_error()
{
   echo "Usage: ${FIRST_ARG} [OPERATION] [ARCH] [VERSION]"
   echo ""
   echo "'airformat' attribute plugin testing script"
   echo "   OPERATION            build/run/list/remove"
   echo "   ARCH                 armhf/aarch64/riscv64/native"
   echo "   VERSION              10/11/12/13/14/"
   echo ""
   echo "This script was written for testing 'airformat' attribute"
   echo "plugin using Docker tools. The plugin will be tested with"
   echo "major compilers and its versions. The scripts will mostly"
   echo "be used for cross-compiling tests. But there is 'native'"
   echo "option to test the plugin onto host machine."
   exit 1
}

check_command_line_arguments()
{
   local found_second_arg=false
   local found_third_arg=false
   local found_fourth_arg=false

   for operation in "${OPERATIONS[@]}"; do 
      if [ "${operation}" == "${SECOND_ARG}" ] ||
         [ "${SECOND_ARG}" == "all" ]; then
         found_second_arg=true
      fi
   done
   for arch in "${ARCHS[@]}"; do
      if [ "${arch}" == "${THIRD_ARG}" ] ||
         [ "${THIRD_ARG}" == "all" ]; then
         found_third_arg=true
      fi
   done
   for version in "${VERSIONS[@]}"; do
      if [ "${version}" == "${FOURTH_ARG}" ] ||
         [ "${FOURTH_ARG}" == "all" ]; then
         found_fourth_arg=true
      fi
   done

   if [ "${found_second_arg}" == false ] || 
      [ "${found_third_arg}" == false ] || 
      [ "$found_fourth_arg" == false ]; then
      usage_error
   fi

   return 0
}

build_docker_image()
{
   local plugin=""
   local arch="${THIRD_ARG}"

   if [ "${FOURTH_ARG}" == "all" ]; then
      for version in "${VERSIONS[@]}"; do
         plugin="plugin-${arch}-${version}"  # docker image name
         docker build -t "${plugin}" --build-arg \
            ARCH="${arch}" --build-arg VERSION="${version}" .
         echo ""
      done
   else
      plugin="plugin-${arch}-${FOURTH_ARG}"
      docker build -t "${plugin}" --build-arg \
         ARCH="${arch}" --build-arg VERSION="${FOURTH_ARG}" .
   fi
 
   return 0
}
 
build_all_docker_images()
{
   local plugin=""

   for arch in "${ARCHS[@]}"; do
      for version in "${VERSIONS[@]}"; do 
         plugin="plugin-${arch}-${version}" # docker image name
         docker build -t "${plugin}" --build-arg \
            ARCH="${arch}" --build-arg VERSION="${version}" .
      done
   done

   return 0
}

run_docker_image()
{
   local plugin=""
   local arch="${THIRD_ARG}"

   echo ""
   if [ "${FOURTH_ARG}" == "all" ]; then
      for version in "${VERSIONS[@]}"; do
         plugin="plugin-${arch}-${version}"  # docker image name
         docker run "${plugin}"
         echo ""
      done
   else
      plugin="plugin-${arch}-${FOURTH_ARG}"
      docker run "${plugin}"
   fi

   return 0
}

run_all_docker_images()
{
   local plugin=""

   echo ""
   for arch in "${ARCHS[@]}"; do
      for version in "${VERSIONS[@]}"; do 
         plugin="plugin-${arch}-${version}" # docker image name
         docker run "$plugin"
      done
   done

   return 0
}
 
list_docker_image()
{
   local plugin=""
   local arch="${THIRD_ARG}"

   echo ""
   echo "REPOSITORY          TAG       IMAGE ID       CREATED             SIZE"
   if [ "${FOURTH_ARG}" == "all" ]; then
      docker images | grep "plugin-${arch}-*" > .txt
      cat .txt
   else
      plugin="plugin-${arch}-${FOURTH_ARG}"
      docker images | grep "${plugin}" > .txt
      cat .txt
   fi
   rm -rf .txt

   return 0
}

list_all_docker_images()
{
   local plugin=""

   echo ""
   echo "REPOSITORY          TAG       IMAGE ID       CREATED             SIZE"
   docker images | grep "plugin-*" > .txt
   cat .txt
   rm -rf .txt
}

remove_docker_image()
{
   local plugin=""
   local arch="${THIRD_ARG}"

   if [ "${FOURTH_ARG}" == "all" ]; then
      for version in "${VERSIONS[@]}"; do
         plugin="plugin-${arch}-${version}"  # docker image name
         docker rmi -f "${plugin}"
      done
   else
      plugin="plugin-${arch}-${FOURTH_ARG}"
      docker rmi -f "${plugin}"
   fi

   return 0
}

remove_all_docker_images()
{
   local plugin=""

   for arch in "${ARCHS[@]}"; do
      for version in "${VERSIONS[@]}"; do 
         plugin="plugin-${arch}-${version}" # docker image name
         docker rmi -f "$plugin"
      done
   done

   return 0
}

main()
{
   check_command_line_arguments

   case "${SECOND_ARG}" in
      build)
         build_docker_image ;;     
      run)
         run_docker_image ;;    
      list)
         list_docker_image ;;      
      remove)
         remove_docker_image ;;  
      all)
         build_all_docker_images
         list_all_docker_images 
         run_all_docker_images
         remove_all_docker_images ;; 
   esac

   return 0
}

main
 