from setuptools import find_packages
from setuptools import setup

setup(
    name='base_com',
    version='0.0.1',
    packages=find_packages(
        include=('base_com', 'base_com.*')),
)
