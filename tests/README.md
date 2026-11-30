

Testing Rack
============


Test categories
---------------

This directory contains tests that should be run before every release of Rack software.

The modules are divided into the following categories, each residing in a separate directory

| Directory              | Contents                   | 
| ---------------------- | -------------------------- | 
| [static-tests]         | C++ code tests             | 
| [unit-tests]           | Units tests of C++ code    | 
| [image-tests]          | Tests for image operators  | 
| [cli-tests]            | Tests of command line usage| 
| [python-tests]         | Tests for Python3 utilities| 


Test data is located under [./data], applied above all by `image-tests` and `cli-tests`.


