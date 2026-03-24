mkdir build
cd build
cmake ..
make -j12

./src/metric_impl/metric_test
./src/metric_accumulator_impl/metric_accumulator_test

cd ..
./build/analyzer -f files/sample.py
