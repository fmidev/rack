

Test data
=========

Testing Rack uses various data sets. Some examples are listed below:

| Directory              | Contents                   | 
| ---------------------- | -------------------------- | 
| (data-fmi)[./data-fmi]   | Radar volumes from Finland | 
| (data-nordic)[./data-nordic] | Radar volumes from BALTRAD | 
| (data-europe)[./data-europe] | Radar volumes from OPERA |  
| (data-synth-geom-basics)[./data-synth-geom-basics] | Geometrical raster images   | 
| (data-synth-precip)[./data-synth-precip]           | Synthetic cloud-like images | 

Basic example
-------------

Retrieving FMI data:
```
make get-data-fmi
```


For more information:
```
make help
```

How the tests use the data
--------------------------

As separate tests may use the same input data, the data is downloaded to a shared directory and
a test environment (directory) accesses them typically using soft links.
Partly, data retrieval is based on detecting the dependencies - the required files - from their local
filenames.


Adding data to examples and tests
---------------------------------



# Download data manually
  # For example, FMI data:
  ```
  scripts/rack-get-data-fmi.sh 2026{08..10}{05,10,15,20,25}1200_radar.polar.fikau.h5
  ```
  or
  ```
  scripts/rack-get-data-fmi.sh 202609261800_radar.polar.fi{anj,kan,kau,luo,nur,kes,kor,kuo,pet,uta,vih,vim}.h5
  ```

# Link the files to the example directories
  # Example:
  ```
  # ENV=overhanging
  cd env/$ENV
  mkdir data
  cd data/
  ln -s ../../../data-fmi
  ln -s data-fmi/2026-09-26/fi???/202609261800_radar.polar.fi???.h5  .
  ```

