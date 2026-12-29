#ifndef SHIBADB_ENGINE_INTERNAL_H
#define SHIBADB_ENGINE_INTERNAL_H

#include "file.h"
#include "shibadb_engine.h"

/*
 * Bracket a caller visitor invocation that runs without the handle lock
 * held (sdb_index_query_documents phase 2). While entered, close and
 * transaction/snapshot begin refuse with SDB_E_BUSY via callback_depth,
 * exactly as inside sdb_index_visit's visitor, so the visitor cannot free
 * the handle the outer call still uses. (Compact/migrate stay allowed:
 * hot-swapping the pager mid-walk is a tested index_visit behaviour.)
 */
sdb_status sdb_engine_callback_enter(sdb_database *database);
void sdb_engine_callback_leave(sdb_database *database);

#if SDB_TESTING
sdb_file *sdb_database_file_for_testing(sdb_database *database);
void sdb_engine_crash_after_compact_phase_for_testing(unsigned phase);
void sdb_engine_crash_after_backup_phase_for_testing(unsigned phase);
void sdb_engine_backup_file_fail_after_for_testing(size_t boundary);
void sdb_engine_backup_file_clear_failure_for_testing(void);
sdb_status sdb_engine_strip_document_reverse_for_testing(
    sdb_database *database,
    const uint8_t *collection,
    size_t collection_size,
    const uint8_t *document_id,
    size_t document_id_size
);
#endif

#endif
