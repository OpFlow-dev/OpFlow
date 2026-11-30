#include <Version.hpp>
#include <hdf5.h>

#include <array>
#include <cstdio>

int main() {
    if (OpFlow::internal::OPFLOW_VERSION_STRING.empty()) return 1;
    constexpr auto path = "opflow-consumer.h5";
    const std::array<int, 4> expected{2, 3, 5, 7};
    const hsize_t size = expected.size();
    const hid_t file = H5Fcreate(path, H5F_ACC_TRUNC, H5P_DEFAULT, H5P_DEFAULT);
    if (file < 0) return 2;
    const hid_t space = H5Screate_simple(1, &size, nullptr);
    if (space < 0) return 3;
    const hid_t dataset = H5Dcreate2(file, "values", H5T_NATIVE_INT, space, H5P_DEFAULT,
                                   H5P_DEFAULT, H5P_DEFAULT);
    if (dataset < 0) return 4;
    if (H5Dwrite(dataset, H5T_NATIVE_INT, H5S_ALL, H5S_ALL, H5P_DEFAULT, expected.data()) < 0)
        return 5;
    if (H5Dclose(dataset) < 0 || H5Sclose(space) < 0 || H5Fclose(file) < 0) return 6;

    const hid_t input = H5Fopen(path, H5F_ACC_RDONLY, H5P_DEFAULT);
    if (input < 0) return 7;
    const hid_t values = H5Dopen2(input, "values", H5P_DEFAULT);
    if (values < 0) return 8;
    std::array<int, 4> actual{};
    if (H5Dread(values, H5T_NATIVE_INT, H5S_ALL, H5S_ALL, H5P_DEFAULT, actual.data()) < 0)
        return 9;
    if (H5Dclose(values) < 0 || H5Fclose(input) < 0) return 10;
    if (std::remove(path) != 0) return 11;
    return actual == expected ? 0 : 12;
}
