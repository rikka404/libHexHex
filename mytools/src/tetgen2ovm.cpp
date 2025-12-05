// #include <iostream>
// #include <fstream>
// #include <vector>
// #include <string>
// #include <stdexcept>
// #include <OpenVolumeMesh/Geometry/VectorT.hh>
// #include <OpenVolumeMesh/Mesh/PolyhedralMesh.hh>
// #include <OpenVolumeMesh/FileManager/FileManager.hh>
// #include <OpenVolumeMesh/Mesh/HexahedralMesh.hh>
// #include <OpenVolumeMesh/Core/OpenVolumeMeshHandle.hh>
// #include <OpenVolumeMesh/Core/GeometryKernel.hh>

// #include <HexHex/Utils/TestMeshes.hh>

// typedef OpenVolumeMesh::Geometry::Vec3f         Vec3f;// 顶点的结构体
// using PolyhedralMeshV3f = OpenVolumeMesh::GeometryKernel<Vec3f>; // 体的定义

// using OVMMesh = PolyhedralMeshV3f;

// class TetGenReader {
// public:
//     bool readNodeFile(const std::string& filename, 
//                      std::vector<std::vector<double>>& vertices) {
//         std::ifstream file(filename);
//         if (!file.is_open()) {
//             throw std::runtime_error("无法打开文件: " + filename);
//         }
        
//         int num_vertices, dimension, num_attributes, has_boundary_markers;
//         file >> num_vertices >> dimension >> num_attributes >> has_boundary_markers;
        
//         if (dimension != 3) {
//             throw std::runtime_error("错误: 只支持3维顶点, 当前维度: " + std::to_string(dimension));
//         }
        
//         vertices.clear();
//         vertices.reserve(num_vertices);
        
//         for (int i = 0; i < num_vertices; ++i) {
//             int index;
//             double x, y, z;
//             file >> index >> x >> y >> z;
            
//             // 跳过属性和边界标记
//             for (int j = 0; j < num_attributes; ++j) {
//                 double attr;
//                 file >> attr;
//             }
//             if (has_boundary_markers) {
//                 int marker;
//                 file >> marker;
//             }
            
//             vertices.push_back({x, y, z});
//         }
        
//         std::cout << "✓ 读取 " << vertices.size() << " 个顶点" << std::endl;
//         return true;
//     }
    
//     bool readEleFile(const std::string& filename,
//                     std::vector<std::vector<int>>& tetrahedra) {
//         std::ifstream file(filename);
//         if (!file.is_open()) {
//             throw std::runtime_error("无法打开文件: " + filename);
//         }
        
//         int num_tetrahedra, nodes_per_tetrahedron, num_attributes;
//         file >> num_tetrahedra >> nodes_per_tetrahedron >> num_attributes;
        
//         if (nodes_per_tetrahedron != 4) {
//             throw std::runtime_error("错误: 只支持四面体单元, 当前节点数: " + std::to_string(nodes_per_tetrahedron));
//         }
        
//         tetrahedra.clear();
//         tetrahedra.reserve(num_tetrahedra);
        
//         for (int i = 0; i < num_tetrahedra; ++i) {
//             int index;
//             int v0, v1, v2, v3;
//             file >> index >> v0 >> v1 >> v2 >> v3;
            
//             // 跳过属性
//             for (int j = 0; j < num_attributes; ++j) {
//                 double attr;
//                 file >> attr;
//             }
            
//             // 转换为0-based索引
//             tetrahedra.push_back({v0-1, v1-1, v2-1, v3-1});
//         }
        
//         std::cout << "✓ 读取 " << tetrahedra.size() << " 个四面体" << std::endl;
//         return true;
//     }
// };

// void printUsage(const std::string& programName) {
//     std::cout << "TetGen 到 OVM 转换工具" << std::endl;
//     std::cout << "用法: " << programName << " <input.node> <input.ele> <output.ovm>" << std::endl;
//     std::cout << std::endl;
//     std::cout << "示例:" << std::endl;
//     std::cout << "  " << programName << " mesh.node mesh.ele mesh.ovm" << std::endl;
//     std::cout << std::endl;
//     std::cout << "参数说明:" << std::endl;
//     std::cout << "  input.node  - TetGen 节点文件" << std::endl;
//     std::cout << "  input.ele   - TetGen 单元文件" << std::endl;
//     std::cout << "  output.ovm  - 输出的 OVM 文件" << std::endl;
// }

// int main(int argc, char* argv[]) {

//     // 处理帮助参数
//     if (argc == 2 && (std::string(argv[1]) == "--help" || std::string(argv[1]) == "-h")) {
//         printUsage(argv[0]);
//         return 0;
//     }
    
//     // 检查参数数量
//     if (argc != 4) {
//         std::cerr << "错误: 参数数量不正确" << std::endl;
//         std::cerr << std::endl;
//         printUsage(argv[0]);
//         return 1;
//     }
    
//     std::string node_file = argv[1];
//     std::string ele_file = argv[2];
//     std::string output_file = argv[3];
    
//     try {
//         std::cout << "开始转换 TetGen 到 OVM..." << std::endl;
//         std::cout << "输入文件: " << node_file << ", " << ele_file << std::endl;
//         std::cout << "输出文件: " << output_file << std::endl;
//         std::cout << std::endl;
        
//         // 读取 TetGen 文件
//         TetGenReader reader;
//         std::vector<std::vector<double>> vertices;
//         std::vector<std::vector<int>> tetrahedra;
        
//         if (!reader.readNodeFile(node_file, vertices)) {
//             return 1;
//         }
        
//         if (!reader.readEleFile(ele_file, tetrahedra)) {
//             return 1;
//         }
        
//         // 创建 OVM 网格
//         OVMMesh mesh;
        
//         // 添加顶点
//         std::vector<OpenVolumeMesh::VertexHandle> vertex_handles;
//         vertex_handles.reserve(vertices.size());
        
//         for (const auto& vertex : vertices) {
//             OpenVolumeMesh::Geometry::Vec3d point(vertex[0], vertex[1], vertex[2]);
//             vertex_handles.push_back(mesh.add_vertex(point));
//         }
        
//         std::cout << "✓ 添加 " << vertex_handles.size() << " 个顶点到 OVM 网格" << std::endl;
        
//         // 添加四面体单元
//         int tetrahedron_count = 0;
//         for (const auto& tet : tetrahedra) {
//             if (tet.size() != 4) {
//                 std::cerr << "警告: 跳过无效的四面体数据" << std::endl;
//                 continue;
//             }
            
//             // 创建四面体的四个三角形面
//             std::vector<std::vector<OpenVolumeMesh::VertexHandle>> faces = {
//                 {vertex_handles[tet[0]], vertex_handles[tet[1]], vertex_handles[tet[2]]},
//                 {vertex_handles[tet[0]], vertex_handles[tet[1]], vertex_handles[tet[3]]},
//                 {vertex_handles[tet[0]], vertex_handles[tet[2]], vertex_handles[tet[3]]},
//                 {vertex_handles[tet[1]], vertex_handles[tet[2]], vertex_handles[tet[3]]}
//             };
            
//             // 添加面到网格
//             std::vector<OpenVolumeMesh::FaceHandle> face_handles;
//             face_handles.reserve(faces.size());
            
//             for (const auto& face_vertices : faces) {
//                 OpenVolumeMesh::FaceHandle fh = mesh.add_face(face_vertices);
//                 face_handles.push_back(fh);
//             }
            
//             // 添加四面体单元
//             mesh.add_cell(face_handles);
//             tetrahedron_count++;
//         }
        
//         std::cout << "✓ 添加 " << tetrahedron_count << " 个四面体单元" << std::endl;
        
//         // 保存为 OVM 格式
//         OpenVolumeMesh::IO::FileManager file_manager;
//         if (file_manager.writeFile(output_file, mesh)) {
//             std::cout << std::endl;
//             std::cout << "✓ 转换成功: " << output_file << std::endl;
//             std::cout << std::endl;
//             std::cout << "网格统计:" << std::endl;
//             std::cout << "  顶点: " << mesh.n_vertices() << std::endl;
//             std::cout << "  边: " << mesh.n_edges() << std::endl;
//             std::cout << "  面: " << mesh.n_faces() << std::endl;
//             std::cout << "  单元: " << mesh.n_cells() << std::endl;
//         } else {
//             throw std::runtime_error("保存失败: " + output_file);
//         }
        
//     } catch (const std::exception& e) {
//         std::cerr << "❌ 错误: " << e.what() << std::endl;
//         return 1;
//     }
    
//     return 0;
// }

// // C++ includes
// #include <iostream>
// #include <vector>

// // Include vector classes
// #include <OpenVolumeMesh/Geometry/VectorT.hh>

// // Include polyhedral mesh kernel
// #include <OpenVolumeMesh/Mesh/PolyhedralMesh.hh>
// #include <OpenVolumeMesh/FileManager/FileManager.hh>
// // Make some typedefs to facilitate(使...容易) your life
// typedef OpenVolumeMesh::Geometry::Vec3f         Vec3f;// 顶点的结构体
// // typedef OpenVolumeMesh::GeometryKernel<Vec3f>   PolyhedralMeshV3f; // 体的定义
// using PolyhedralMeshV3f = OpenVolumeMesh::GeometryKernel<Vec3f>;
// int main(int _argc, char** _argv) {

//     // Create mesh object
//     PolyhedralMeshV3f myMesh;

//     // Add eight(可能作者想生成一个体但是并没有，生成了一个四棱锥) vertices
//     OpenVolumeMesh::VertexHandle v0 = myMesh.add_vertex(Vec3f( 0.0, 0.0, 0.0));
//     OpenVolumeMesh::VertexHandle v1 = myMesh.add_vertex(Vec3f( 1.0, 0.0, 0.0));
//     OpenVolumeMesh::VertexHandle v2 = myMesh.add_vertex(Vec3f( 1.0, 1.0, 0.0));
//     OpenVolumeMesh::VertexHandle v3 = myMesh.add_vertex(Vec3f( 0.0, 1.0, 0.0));
//     OpenVolumeMesh::VertexHandle v4 = myMesh.add_vertex(Vec3f( 0.0, 0.0, 1.0));
// 	OpenVolumeMesh::VertexHandle v5 = myMesh.add_vertex(Vec3f( 1.0, 0.0, 1.0));
// 	OpenVolumeMesh::VertexHandle v6 = myMesh.add_vertex(Vec3f( 1.0, 1.0, 1.0));
// 	OpenVolumeMesh::VertexHandle v7 = myMesh.add_vertex(Vec3f( 0.0, 1.0, 1.0));
    
//     std::vector<OpenVolumeMesh::VertexHandle> vertices;
    
//     // Add faces
// 	vertices.push_back(v0); vertices.push_back(v3); vertices.push_back(v2); vertices.push_back(v1);
//     OpenVolumeMesh::FaceHandle f0 = myMesh.add_face(vertices);
    
//     vertices.clear();
//     vertices.push_back(v4); vertices.push_back(v5);vertices.push_back(v6); vertices.push_back(v7);
//     OpenVolumeMesh::FaceHandle f1 = myMesh.add_face(vertices);
    
//     vertices.clear();
// 	vertices.push_back(v0); vertices.push_back(v1); vertices.push_back(v5); vertices.push_back(v4);
//     OpenVolumeMesh::FaceHandle f2 = myMesh.add_face(vertices);
    
//     vertices.clear();
//     vertices.push_back(v1); vertices.push_back(v2);vertices.push_back(v6); vertices.push_back(v5);
//     OpenVolumeMesh::FaceHandle f3 = myMesh.add_face(vertices);

// 	vertices.clear();
// 	vertices.push_back(v2); vertices.push_back(v3); vertices.push_back(v7); vertices.push_back(v6);
// 	OpenVolumeMesh::FaceHandle f4 = myMesh.add_face(vertices);
    
// 	vertices.clear();
// 	vertices.push_back(v0); vertices.push_back(v4); vertices.push_back(v7); vertices.push_back(v3);
// 	OpenVolumeMesh::FaceHandle f5 = myMesh.add_face(vertices);
    
//     std::vector<OpenVolumeMesh::HalfFaceHandle> halffaces;
    
//     // Add first Hexahedron
//     halffaces.push_back(myMesh.halfface_handle(f0, 1)); // 0 1 4 正面
//     halffaces.push_back(myMesh.halfface_handle(f1, 1)); // 1 2 4 正面
//     halffaces.push_back(myMesh.halfface_handle(f2, 1)); // 0 1 2 背面
//     halffaces.push_back(myMesh.halfface_handle(f3, 1)); // 0 4 2 底面
// 	halffaces.push_back(myMesh.halfface_handle(f4, 1)); // 0 1 2 背面
// 	halffaces.push_back(myMesh.halfface_handle(f5, 1)); // 0 4 2 底面
//     myMesh.add_cell(halffaces);
    


//     // Print positions of vertices to std out
//     for(OpenVolumeMesh::VertexIter v_it = myMesh.vertices_begin();
//             v_it != myMesh.vertices_end(); ++v_it) {

//         std::cout << "Position of vertex " << v_it->idx() << ": " <<
//             myMesh.vertex(*v_it) << std::endl;
//     }
// 	OpenVolumeMesh::IO::FileManager fileManager;
// 	fileManager.writeFile("cube.ovm", myMesh);

//     return 0;
// }

#include <iostream>
#include <vector>

#include <OpenVolumeMesh/Geometry/VectorT.hh>
#include <OpenVolumeMesh/Mesh/PolyhedralMesh.hh>
#include <OpenVolumeMesh/FileManager/FileManager.hh>

typedef OpenVolumeMesh::Geometry::Vec3f Vec3f;
using PolyhedralMeshV3f = OpenVolumeMesh::GeometryKernel<Vec3f>;

int main() {

    PolyhedralMeshV3f mesh;

    // ---- 1. Create 4 vertices ----
    auto v0 = mesh.add_vertex(Vec3f(0.0, 0.0, 0.0));
    auto v1 = mesh.add_vertex(Vec3f(1.0, 0.0, 0.0));
    auto v2 = mesh.add_vertex(Vec3f(0.0, 1.0, 0.0));
    auto v3 = mesh.add_vertex(Vec3f(0.0, 0.0, 1.0));

    // ---- 2. Create 4 triangular faces ----
    std::vector<OpenVolumeMesh::VertexHandle> verts;

    verts = {v0, v2, v1};
    auto f0 = mesh.add_face(verts);

    verts = {v0, v1, v3};
    auto f1 = mesh.add_face(verts);

    verts = {v1, v2, v3};
    auto f2 = mesh.add_face(verts);

    verts = {v2, v0, v3};
    auto f3 = mesh.add_face(verts);

    // ---- 3. Four halffaces for a tetrahedron ----
    std::vector<OpenVolumeMesh::HalfFaceHandle> halffaces;
    halffaces.push_back(mesh.halfface_handle(f0, 1));
    halffaces.push_back(mesh.halfface_handle(f1, 1));
    halffaces.push_back(mesh.halfface_handle(f2, 1));
    halffaces.push_back(mesh.halfface_handle(f3, 1));

    mesh.add_cell(halffaces);

    // ---- 4. Output ----
    OpenVolumeMesh::IO::FileManager fm;
    fm.writeFile("tetrahedron.ovm", mesh);

    std::cout << "Generated tetrahedron.ovm\n";
    return 0;
}
