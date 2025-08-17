#include "mins/detabace.h"

int db_open(Database *db, const char *filename) {
    db->db_file = (char *)filename;
    int rc = sqlite3_open(filename, &db->conn);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db->conn));
        return rc;
    }
    return 0;
}

void db_close(Database *db) {
    if (db->conn) {
        sqlite3_close(db->conn);
        db->conn = NULL;
    }
}

int db_execute(Database *db, const char *sql) {
    char *err_msg = NULL;
    int rc = sqlite3_exec(db->conn, sql, 0, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
    return rc;
}

int db_query(Database *db, const char *sql) {
    char *err_msg = NULL;
    int rc = sqlite3_exec(db->conn, sql, db_callback, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
    return rc;
}

int db_callback(void *NotUsed, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}
