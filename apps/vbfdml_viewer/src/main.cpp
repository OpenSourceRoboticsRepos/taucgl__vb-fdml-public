#include "run_time.h"
#include "read_input.h"
#include "marching_voxels.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <regex>
#include <iterator>

struct vec2
{
    float x, y;
};

int main(void)
{
    const int n = 200;
    const int d = 3;

    BoxExtent be;
    be.Init(d);
    be.extent[0] = 15;
    be.extent[1] = 15;
    be.extent[2] = 7;

    VoxelBuffer vb;
    vb.Init(n, d);

    const char* mv_cl_path = "../resources/kernels/marching_voxels.cl";
    const char* imp_f_path = "../resources/kernels/fdml_demo.cl";
    // const char* imp_f_path = "../resources/kernels/test.cl";

    std::ifstream imp_f_fp(imp_f_path);
    std::stringstream imp_f_ss;
    imp_f_ss << imp_f_fp.rdbuf();
    imp_f_fp.close();
    std::string imp_f_str = imp_f_ss.str();
    std::string imp_f_macro;
    load_poly_to_ocl_macro("../resources/polygons/lab.poly", imp_f_macro);
    imp_f_str = imp_f_macro + imp_f_str;

    RUN_TIME(MarchingVoxels, mv_cl_path, imp_f_str.c_str(), be, vb, true);

    // for (int i = 0; i < n; i++)
    //     for (int j = 0; j < n; j++)
    //         for (int k = 0; k < n; k++)
    //             std::cout << vb.buffer[i + n*j + n*n*k] << " ";
    // std::cout << std::endl;

    // Export *.PLY point cloud
    vb.ExportOBJ("../tmp/test.obj", be);


    be.Delete();
    vb.Delete();
}