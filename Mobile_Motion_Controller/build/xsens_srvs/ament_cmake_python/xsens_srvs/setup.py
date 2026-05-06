from setuptools import find_packages
from setuptools import setup

setup(
    name='xsens_srvs',
    version='1.2.0',
    packages=find_packages(
        include=('xsens_srvs', 'xsens_srvs.*')),
)
