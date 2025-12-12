from setuptools import setup, Extension
import pybind11

cpp_args = ['-std=c++11', '-O3']

ext_modules = [
    Extension(
        'anomaly_detector',
        ['cpp_core/bindings.cpp', 'cpp_core/anomaly_detector.cpp'],
        include_dirs=[pybind11.get_include(), 'cpp_core'],
        language='c++',
        extra_compile_args=cpp_args,
    ),
]

setup(
    name='anomaly_detector',
    version='0.1.0',
    author='Antigravity',
    description='High-speed geospatial anomaly detector',
    ext_modules=ext_modules,
)
