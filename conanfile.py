from conan import ConanFile
from conan.tools.cmake import CMake, CMakeToolchain, cmake_layout, CMakeDeps

class DrogonAuditPluginConan(ConanFile):
    name = "drogon_audit_plugin"
    version = "0.1.0"
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeDeps", "CMakeToolchain"

    def requirements(self):
        self.requires("drogon/[>=1.9.12 <2]")
        self.requires("jsoncpp/[>=1.9.5 <2]")

    def default_options(self):
        self.options["drogon/*"].with_postgres = True

    def layout(self):
        cmake_layout(self)
