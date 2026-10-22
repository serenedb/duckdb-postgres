#include "postgres_connection_string.hpp"

#include <string>
#include <memory>
#include <libpq-fe.h>

#include "duckdb.hpp"

#include "dbconnector/query/query_writer.hpp"

namespace duckdb {

string PostgresConnectionString::Escape(const string &input) {
	using namespace dbconnector::query;
	auto config = QueryWriter::CreateConfig('\'', QuoteEscapeStyle::BACKSLASH);
	return QueryWriter::WriteQuotedAndEscaped(config, input);
}

string PostgresConnectionString::Option(const string &name, const string &value) {
	return name + "=" + Escape(value) + " ";
}

string PostgresConnectionString::ExtractOption(const KeyValueSecret &kv_secret, const string &name) {
	Value input_val = kv_secret.TryGetValue(Identifier(name));
	if (input_val.IsNull()) {
		// not provided
		return string();
	}
	return Option(name, input_val.ToString());
}

bool PostgresConnectionString::IsURI(const string &conn_string) {
	return StringUtil::StartsWith(conn_string, "postgresql://") || StringUtil::StartsWith(conn_string, "postgres://");
}

vector<std::pair<string, string>> PostgresConnectionString::Parse(const string &conn_string) {
	char *errmsg = nullptr;
	std::unique_ptr<PQconninfoOption, void (*)(PQconninfoOption *)> options(
	    PQconninfoParse(conn_string.c_str(), &errmsg), PQconninfoFree);
	if (errmsg) {
		PQfreemem(errmsg);
	}
	if (!options) {
		throw InvalidInputException("Failed to parse the Postgres connection string, expected keyword=value pairs or "
		                            "postgresql://[userspec@][hostspec][/dbname][?paramspec]");
	}
	vector<std::pair<string, string>> result;
	for (auto option = options.get(); option->keyword; option++) {
		if (option->val) {
			result.emplace_back(option->keyword, option->val);
		}
	}
	return result;
}

string PostgresConnectionString::ToKeyValue(const string &conn_string) {
	if (!IsURI(conn_string)) {
		return conn_string;
	}
	string result;
	for (auto &option : Parse(conn_string)) {
		result += Option(option.first, option.second);
	}
	return result;
}

} // namespace duckdb
