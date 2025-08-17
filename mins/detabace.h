#ifndef DATABASE_H
#define DATABASE_H

#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Structure to hold database connection
typedef struct {
    sqlite3 *conn;
    char *db_file;
} Database;

// Open a database file
int db_open(Database *db, const char *filename);

// Close the database
void db_close(Database *db);

// Execute a query that does not return results (INSERT, UPDATE, DELETE)
int db_execute(Database *db, const char *sql);

// Execute a SELECT query and print results
int db_query(Database *db, const char *sql);

// Callback function for SELECT queries
int db_callback(void *NotUsed, int argc, char **argv, char **azColName);

#endif // DATABASE_H
