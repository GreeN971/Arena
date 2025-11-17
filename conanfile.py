from conan import ConanFile
from conan.tools.cmake import CMake
from conan.tools.cmake.layout import cmake_layout

class arena(ConanFile):
    settings = "os", "build_type", "compiler", "arch"
    generators = "CMakeToolchain", "CMakeDeps"
    
    author = "Patrik Zahálka"
    topics = ("Memory Arena", "Crossplatform")
    url = "https://github.com/GreeN971/Arena.git"

    #def requirements(self):

    def layout(self):
        cmake_layout(self)

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()