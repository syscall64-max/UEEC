#ifndef UEEC3_METADATA_VALIDATE_H
#define UEEC3_METADATA_VALIDATE_H
#include "ueec3_metadata_read.h"

/* Validate the record-level relationships of the narrow EXIT experiment.
 * No file data offsets, name table, granulation or load policy are inferred.
 * This is not a complete container validator or an execution authorization.
 */
static inline int ueec3_validate_exit_records(
    const ueec3_file_fields *file, const ueec3_package_fields *pkg,
    const ueec3_layout_fields *layout, const ueec3_mapping_fields *map,
    const ueec3_section_fields *code, unsigned expected_machine)
{
    if (!file || !pkg || !layout || !map || !code ||
        expected_machine > 11 || file->endian > 1 ||
        file->version != 2 || file->packages != 1 ||
        pkg->encode > 1 || pkg->kernel_mode || pkg->user_mode != 1 ||
        pkg->program != 1 || pkg->library || pkg->service ||
        pkg->console > 1 || pkg->machine_type != 0 ||
        pkg->machine != expected_machine || pkg->system_type != 2 ||
        pkg->system != 2 || pkg->section_count != 2 ||
        !ueec3_width(pkg->format) || layout->section != 1 ||
        layout->load_type != 0 || map->package != 0 ||
        map->section != 1 || code->type != 1 ||
        code->data_size == 0 || code->data_size > code->section_size)
        return 0;
    unsigned w=ueec3_width(pkg->format);
    if (w<8 && ((layout->address | code->section_size | code->data_size) >> (8u*w)))
        return 0;
    return 1;
}
#endif
