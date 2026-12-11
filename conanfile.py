from conan import ConanFile
from conan.tools.cmake import CMake, CMakeDeps, CMakeToolchain, cmake_layout

required_conan_version = ">=2.28.0"


class QtInstallerFrameworkConan(ConanFile):
    name = "installer-framework"
    version = "4.11.0"
    package_type = "application"
    settings = "os", "arch", "compiler", "build_type"

    def requirements(self):
        self.requires("qtifw-qt/6.11.1")
        self.requires("zlib/1.3.2")
        self.requires("bzip2/1.0.8")
        self.requires("xz_utils/5.8.3")

    def build_requirements(self):
        self.tool_requires("cmake/[>=3.21.1 <4]")
        self.tool_requires("ninja/[>=1.12 <2]")

    def layout(self):
        cmake_layout(self)

    def generate(self):
        CMakeToolchain(self, generator="Ninja").generate()
        CMakeDeps(self).generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()
