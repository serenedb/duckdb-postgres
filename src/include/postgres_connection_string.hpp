//===----------------------------------------------------------------------===//
//                         DuckDB
//
// postgres_binary_writer.hpp
//
//
//===----------------------------------------------------------------------===//

#pragma once

#include <string>

#include "duckdb.hpp"

namespace duckdb {

struct PostgresConnectionString {
	static string Escape(const string &input);

	static string Option(const string &name, const string &value);

	static string ExtractOption(const KeyValueSecret &kv_secret, const string &name);

	//! Whether libpq reads the connection string as a URI rather than key/value pairs
	static bool IsURI(const string &conn_string);

	static vector<std::pair<string, string>> Parse(const string &conn_string);

	static string ToKeyValue(const string &conn_string);
};

} // namespace duckdb
