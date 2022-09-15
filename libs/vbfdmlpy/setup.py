from distutils.core import setup
package_data = {'': ['@VBFDMLPY_TARGET_LINKER_FILE@', 'vbfdml.pyi']}
setup(name='vbfdml',
      version='@CMAKE_PROJECT_VERSION_MAJOR@.@CMAKE_PROJECT_VERSION_MINOR@',
      description='Classification and Nearest Neighbor Library',
      py_modules=['vbfdml'],
      packages=[''],
      platforms=['any'],
      author='@VBFDML_PROJECT_AUTHORS@',
      author_email='@VBFDML_PROJECT_EMAILS@',
      url='@VBFDML_PROJECT_URL@',
      package_data=package_data,
      license='proprietary')
