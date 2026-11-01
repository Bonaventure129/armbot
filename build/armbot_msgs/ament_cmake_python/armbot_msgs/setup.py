from setuptools import find_packages
from setuptools import setup

setup(
    name='armbot_msgs',
    version='0.0.0',
    packages=find_packages(
        include=('armbot_msgs', 'armbot_msgs.*')),
)
