#include"Students.h"
#include "DBHelper.h"
#include<iostream>
#include<iomanip>
#include<string>
#include"sqlite3.h"
#include<fstream>

using namespace std;

DBHelper::DBHelper(): db_(nullptr) {}

DBHelper& DBHelper::getInstance()
{
	static DBHelper instance;
	return instance;
}
 
bool DBHelper::open(const string& dbFile)
{
	int rc = sqlite3_open(dbFile.c_str(), &db_);
	if (rc != SQLITE_OK)
	{
		cerr << "无法打开数据库：" << sqlite3_errmsg << endl;
		db_ = nullptr;
		return false;
	}

	cout << "数据库打开成功" << dbFile << endl;
	return true;
}

void DBHelper::close()
{
	if (db_)
	{
		sqlite3_close(db_);
		db_ = nullptr;
		cout << "数据库已关闭" << endl;
	}
}

bool DBHelper::execute(const string& sql)
{
	if (!db_)
	{
		cerr << "数据库未打开" << endl;
		return false;
	}

	char* errMsg = nullptr;
	int rc = sqlite3_exec(db_, sql.c_str(), nullptr, 0, &errMsg);
	if (rc != SQLITE_OK)
	{
		cerr << "SQL error : " << errMsg << endl;
		sqlite3_free(errMsg);
		return false;
	}
	return true;
}   

DBHelper::~DBHelper()
{
	close();
}

bool DBHelper::init()
{
	const char* sql = R"(
        CREATE TABLE IF NOT EXISTS Student (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            age INTEGER,
            major TEXT
        );
    )";
	return execute(sql);
}

bool DBHelper::addStudent(Students& student)
{
	if (!db_) return false;

	const char* sql = "INSERT INTO Student(name, age, major) VALUES (?, ?, ?);";
	sqlite3_stmt* stmt = nullptr;

	if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK) {
		std::cerr << "Prepare failed: " << sqlite3_errmsg(db_) << std::endl;
		return false;
	}

	sqlite3_bind_text(stmt, 1, student.getName().c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_bind_int(stmt, 2, student.getAge());
	sqlite3_bind_text(stmt, 3, student.getMajor().c_str(), -1, SQLITE_TRANSIENT);

	if (sqlite3_step(stmt) != SQLITE_DONE) {
		std::cerr << "Insert failed: " << sqlite3_errmsg(db_) << std::endl;
		sqlite3_finalize(stmt);
		return false;
	}

	// 获取自增 ID
	int newId = static_cast<int>(sqlite3_last_insert_rowid(db_));
	student.setId(newId);

	sqlite3_finalize(stmt);
	return true;
}

void DBHelper::displayALL()
{
	const char* sql = "SELECT id,name,age,major FROM Student";
	sqlite3_stmt* stmt = nullptr;

	if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK) {
		cerr << "Prepare failed: " << sqlite3_errmsg(db_) << endl;
		return ;
	}

	while (sqlite3_step(stmt)==SQLITE_ROW)
	{
		int id = sqlite3_column_int(stmt, 0);
		const char* name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
		int age = sqlite3_column_int(stmt, 2);
		const char* major = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
		cout << id << "\t" << name << "\t" << age << "\t" << major << endl;
	}

	sqlite3_finalize(stmt);
}

bool DBHelper::findById(int id, Students& student)
{
	if (!db_) return false;

	const char* sql = "SELECT* FROM Student WHERE id=?;";
	sqlite3_stmt* stmt = nullptr;

	if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK)
	{
		std::cerr << "Prepare failed: " << sqlite3_errmsg(db_) << std::endl;
		return false;
	}

	sqlite3_bind_int(stmt, 1, id);

	if (sqlite3_step(stmt) == SQLITE_ROW)
	{
		int foundId = sqlite3_column_int(stmt, 0);
		const char* foundName = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
		int foundAge= sqlite3_column_int(stmt, 2);
		const char* foundMajor = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
		
		student = Students(foundId,foundName, foundAge, foundMajor);
		
		sqlite3_finalize(stmt);
		return true;
	}
	else
	{
		sqlite3_finalize(stmt);
		return false;
	}

	
}

bool DBHelper::deleteStudent(int id)
{
	if (!db_) return false;
	const char* sql = "DELETE FROM Student WHERE id=?";
	sqlite3_stmt* stmt = nullptr;

	if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK)
	{
		cerr << "Prepare failed: " << sqlite3_errmsg(db_) << endl;
		return false;
	}

	sqlite3_bind_int(stmt, 1, id);

	if (sqlite3_step(stmt)==SQLITE_DONE)
	{
		sqlite3_finalize(stmt);
		return true;
	}
	else
	{
		sqlite3_finalize(stmt);
		return false;
	}
}

bool DBHelper::updateStudent(const Students& student)
{
	if (!db_) return false;
	const char* sql = "UPDATE Student SET name = ?,age = ?, major = ? WHERE id = ?;";
    sqlite3_stmt* stmt = nullptr;

	if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK)
	{
		cerr << "Prepare failed: " << sqlite3_errmsg(db_) << endl;
		return false;
	}

	sqlite3_bind_text(stmt, 1, student.getName().c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_bind_int(stmt, 2, student.getAge());
	sqlite3_bind_text(stmt, 3, student.getMajor().c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_bind_int(stmt, 4, student.getId());
	if (sqlite3_step(stmt))
	{
		sqlite3_finalize(stmt);
		return true;
	}
	else
	{
		sqlite3_finalize(stmt);
		return false;
	}
}

void DBHelper:: displayALLSortedByName()
{
	if (!db_) return;
	const char* sql = "SELECT* FROM Student ORDER BY name ASC;";
	sqlite3_stmt* stmt = nullptr;

	if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK)
	{
		cerr << "Prepare failed: " << sqlite3_errmsg(db_) << endl;
		return;
	}

	cout << "\n--- All Students (Sorted by Name) ---\n";
	cout << left << setw(5) << "ID"
		<< setw(15) << "Name"
		<< setw(5) << "Age"
		<< "Major" << endl;
	cout << string(40, '-') << endl;

	while (sqlite3_step(stmt) == SQLITE_ROW)
	{
		int id = sqlite3_column_int(stmt, 0);
		string name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
		int age = sqlite3_column_int(stmt, 2);
		string major = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));

		cout << left << setw(5) << id
			<< setw(15) << name
			<< setw(5) << age
			<< major << endl;
	}

	sqlite3_finalize(stmt);
}

void DBHelper::displayALLSortedByAge(bool ascending)
{
	if (!db_) return;
	string order = ascending ? "ASC" : "DESC";
	string sql = "SELECT* FROM Student ORDER BY age "+order+" ;";
	sqlite3_stmt* stmt = nullptr;

	if (sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
	{
		cerr << "Prepare failed: " << sqlite3_errmsg(db_) << endl;
		return;
	}

	cout << "\n--- All Students (Sorted by Name) ---\n";
	cout << left << setw(5) << "ID"
		<< setw(15) << "Name"
		<< setw(5) << "Age"
		<< "Major" << endl;
	cout << string(40, '-') << endl;

	while (sqlite3_step(stmt) == SQLITE_ROW)
	{
		int id = sqlite3_column_int(stmt, 0);
		string name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
		int age = sqlite3_column_int(stmt, 2);
		string major = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));

		cout << left << setw(5) << id
			<< setw(15) << name
			<< setw(5) << age
			<< major << endl;
	}

	sqlite3_finalize(stmt);
}

void DBHelper::shouStatistics()
{
	if (!db_) return;
	const char* countSql = "SELECT COUNT(*) FROM Student;";
	const char* avgSql = "SELECT AVG(age) FROM Student;";

	sqlite3_stmt* countStmt;
	sqlite3_stmt* avgStmt;

	if (sqlite3_prepare_v2(db_, countSql, -1, &countStmt, nullptr) != SQLITE_OK)
	{
		cerr << "Failed to prepare count statement: " << sqlite3_errmsg(db_) << endl;
		return;
	}
	if (sqlite3_step(countStmt) == SQLITE_ROW)
	{
		int total = sqlite3_column_int(countStmt, 0);
		cout << "Total students: " << total << endl;
	}
	sqlite3_finalize(countStmt);


	if (sqlite3_prepare_v2(db_, avgSql, -1, &avgStmt, nullptr) != SQLITE_OK)
	{
		cerr << "Failed to prepare avg statement: " << sqlite3_errmsg(db_) << endl;
		return;
	}
	if (sqlite3_step(avgStmt) == SQLITE_ROW)
	{
		double avgAge = sqlite3_column_double(avgStmt, 0);
		if (sqlite3_column_type(avgStmt, 0) == SQLITE_NULL) {
			cout << "Average age: N/A (no students)" << endl;
		}
		else {
			cout << "Average age: " << fixed << setprecision(2) << avgAge << endl;
		}
	}
	sqlite3_finalize(avgStmt);

}

void DBHelper::exportToCSV(const string& filename)
{
	if (!db_)
	{
		cerr << "[Error] Database not opened.\n";
		return;
	}
	const char* sql = "SELECT * FROM Student;";
	sqlite3_stmt* stmt;

	if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK) {
		cerr << "Failed to prepare statement: " << sqlite3_errmsg(db_) << endl;
		return;
	}

	ofstream outFile(filename);
	if (!outFile)
	{
		cerr << "Cannot open file: " << filename << endl;
		sqlite3_finalize(stmt);
		return;
	}

	outFile << "id,name,age,major\n";

	while (sqlite3_step(stmt) == SQLITE_ROW)
	{
		int id = sqlite3_column_int(stmt, 0);
		string name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
		int age = sqlite3_column_int(stmt, 2);
		string major = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        outFile << id << "," << name << "," << age << "," << major << "\n";
	}

	outFile.close();
	sqlite3_finalize(stmt);
	cout << "Exported to " << filename << " successfully.\n";
	
}