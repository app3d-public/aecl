#pragma once

#include <acul/io/ofstream.hpp>
#include <acul/io/ostream.hpp>
#include <acul/type_traits.hpp>
#include <acul/hash/hl_hashmap.hpp>
#include <acul/op_result.hpp>
#include <acul/string/sstream.hpp>
#include <aecl/symbol_export.h>
#include <oneapi/tbb/concurrent_unordered_set.h>
#include <umbf/ext/material/material.hpp>
#include <umbf/ext/scene/utils.hpp>
#include "../export.hpp"

namespace aecl::scene::obj
{
    // Policy for exporting objects
    struct ObjExportFlagBits
    {
        enum enum_type
        {
            // Mesh Group Policy
            object_policy_default = 0x0, // Exporting all object in 'default' group (without grouping)
            object_policy_groups = 0x1,  // Exporting objects with 'g' flag
            object_policy_objects = 0x2, // Exporting objects with 'o' flag
            materials_pbr = 0x4          // Using PBR materials workflow
        };
        using flag_bitmask = acul::true_type;
    };

    using ObjExportFlags = acul::flags<ObjExportFlagBits>;

    struct MaterialRef
    {
        umbf::MaterialBinding *info = nullptr;
        umbf::Material *mat = nullptr;
    };

    // OBJ file exporter
    class AECL_CLASS_EXPORT Exporter final : public IExporter
    {
    public:
        ObjExportFlags obj_flags;
        /**
         * Constructs an Exporter object with the given parameters.
         *
         * @param path The path to the output file.
         */
        Exporter(const acul::string &path) : IExporter(path) {}

        /**
         * Saves the exported scene to the output file.
         *
         * @return `true` if the export was successful, `false` otherwise.
         */
        AECL_EXPORT acul::op_result save() override;

    private:
        acul::hl_hashmap<amal::vec2, u32> _vt_map;
        acul::hl_hashmap<amal::vec3, u32> _vn_map;
        acul::hashmap<u64, MaterialRef> _material_map;
        bool _all_materials_exist = true;

        AECL_NO_EXPORT void write_vertices(umbf::mesh::Geometry &geometry, const acul::vector<umbf::mesh::VertexGroup> &groups,
                            acul::stringstream &ss);
        AECL_NO_EXPORT void write_faces(umbf::mesh::Mesh *meta, acul::stringstream &os, const acul::vector<u32> &faces);
        AECL_NO_EXPORT void write_triangles(umbf::mesh::Mesh *meta, acul::stringstream &os, const acul::vector<u32> &faces,
                             const acul::vector<umbf::mesh::VertexGroup> &groups);
        AECL_NO_EXPORT bool write_texture(acul::stringstream &os, const acul::string &token, u64 texture_id);

        AECL_NO_EXPORT bool write_material(const umbf::MaterialBinding *material_info, const umbf::Material *material,
                            acul::ostream &os);
        AECL_NO_EXPORT bool write_mtllib_info(acul::ofstream &mtl_stream, acul::stringstream &obj_stream);
        AECL_NO_EXPORT bool write_mtl(acul::ofstream &stream);
        AECL_NO_EXPORT u32 write_object(const Asset &object, acul::stringstream &stream);
    };
} // namespace aecl::scene::obj
