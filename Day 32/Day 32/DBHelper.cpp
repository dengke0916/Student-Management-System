#include"Students.h"
#include "DBHelper.h"
#include<iostream>
#include<iomanip>
#include<string>
#include"Logger.h"
#include"sqlite3.h"
#include<fstream>

using namespace std;

// 构造函数，初始化数据库指针为 nullptr
DBHelper::DBHelper() : db_(nullptr){};

//使用 get instance 创造一个唯一的dbHelper类
 DBHelper& DBHelper::getInstance()
{
	static DBHelper instance;
	return instance;
}
  /*
  打开 SQLite 数据库文件
  dbFile 数据库文件名（如 "students.db"）
  return true 打开成功，false 打开失败
  如果打开失败，会输出错误信息并返回 false，
  调用者应根据返回值决定是否继续运行。
  */
bool DBHelper::open(const string& dbFile)
{
	
		
	int rc = sqlite3_open(dbFile.c_str(), &db_);
	if (rc != SQLITE_OK)
	{
		Logger::log(ERROR,sqlite3_errmsg(db_));
		db_ = nullptr;
		return false;
	}

	Logger::log(INFO, "Opened database successfully");
	return true;
}

// 关闭数据库连接，释放资源
void DBHelper::close()
{
	if (db_)
	{
		sqlite3_close(db_);
		db_ = nullptr;
		Logger::log(INFO, "Closed database successfully");
	}
}

//单独封装sqlite中的exec执行函数，可做简单调用
bool DBHelper::execute(const string& sql)
{
	if (!db_)
	{
		Logger::log(ERROR, "Database not opened");
		return false;
	}

	char* errMsg = nullptr;
	int rc = sqlite3_exec(db_, sql.c_str(), nullptr, 0, &errMsg);
	if (rc != SQLITE_OK)
	{
		Logger::log(ERROR, errMsg);
		sqlite3_free(errMsg);
		return false;
	}
	return true;
}   

//析构函数，关闭数据库连接
DBHelper::~DBHelper()
{
	
	close();
}

  /*
  创建 students 表（如果不存在）
  表结构：id (主键), name, age, major
  如果创建失败，会输出错误信息。
  */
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
	bool result = execute(sql);
	if (result)
	{
		Logger::log(INFO, "Student table initialized");
	}
	return result;
}

 /*
 向 students 表中插入一条学生记录
 id 学号（主键）
 name 姓名
 age 年龄
 major 专业
 如果数据库未打开或插入失败，会输出错误信息。
 */
bool DBHelper::addStudent(Students& student)
{
 
	if (!db_)
	{
		Logger::log(ERROR, "Database not opened");
		return false;
	}
	const char* sql = "INSERT INTO Student(name, age, major) VALUES (?, ?, ?);";
	sqlite3_stmt* stmt = nullptr;

	if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK)
	{
		string err = "Prepare failed: ";
		err += sqlite3_errmsg(db_);
		Logger::log(ERROR, err.c_str());
		return false;
	}

	sqlite3_bind_text(stmt, 1, student.getName().c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_bind_int(stmt, 2, student.getAge());
	sqlite3_bind_text(stmt, 3, student.getMajor().c_str(), -1, SQLITE_TRANSIENT);

	if (sqlite3_step(stmt) != SQLITE_DONE)
	{
		string err = "Insert failed: ";
		err += sqlite3_errmsg(db_);
		Logger::log(ERROR, err.c_str());
		sqlite3_finalize(stmt);
		return false;
	}

	// 获取自增 ID
	int newId = static_cast<int>(sqlite3_last_insert_rowid(db_));
	student.setId(newId);
	Logger::log(INFO, ("Student added: " + student.getName()).c_str());

	sqlite3_finalize(stmt);
	return true;
}

// 查询并打印 students 表中的所有记录
void DBHelper::displayALL()
{
	if (!db_)
	{
		Logger::log(ERROR, "Database not opened");
		return;
	}
	const char* sql = "SELECT id,name,age,major FROM Student";
	sqlite3_stmt* stmt = nullptr;

	if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK)
	{
		string err = "Prepare failed: ";
		err += sqlite3_errmsg(db_);
		Logger::log(ERROR, err.c_str());
		return ;
	}

	Logger::log(INFO, "Displaying all students");
	while (sqlite3_step(stmt)==SQLITE_ROW)
	{
		int id = sqlite3_column_int(stmt, 0);
		const char* name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
		int age = sqlite3_column_int(stmt, 2);
		const char* major = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
		cout << id << "\t" << name << "\t" << age << "\t" << major << endl;
	}

    Logger::log(INFO, "Display completed");
	sqlite3_finalize(stmt);
}

   /*
   根据 ID 查找单个学生记录并打印
   id 要查找的学号
   如果未找到或数据库未打开，会输出相应提示。
   */
bool DBHelper::findById(int id, Students& student)
{
   
	if (!db_)
	{
		Logger::log(ERROR, "Database not opened");
		return false;
	}
	const char* sql = "SELECT* FROM Student WHERE id=?;";
	sqlite3_stmt* stmt = nullptr;

	if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK)
	{
		string err = "Prepare failed: ";
		err += sqlite3_errmsg(db_);
		Logger::log(ERROR, err.c_str());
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
		Logger::log(INFO, ("Student found with ID: " + to_string(id)).c_str());
		sqlite3_finalize(stmt);
		return true;
	}
	else
	{
		Logger::log(WARING, ("No student found with ID: " + to_string(id)).c_str());
		sqlite3_finalize(stmt);
		return false;
	}

	
}

    /*
    根据 ID 删除学生记录
    id 要删除的学号
    如果删除失败或未找到记录，会输出提示信息。
    */
bool DBHelper::deleteStudent(int id)
{
	
	if (!db_)
	{
		Logger::log(ERROR, "Database not opened");
		return false;
	}

	const char* sql = "DELETE FROM Student WHERE id=?";
	sqlite3_stmt* stmt = nullptr;

	if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK)
	{
		string err = "Prepare failed: ";
		err += sqlite3_errmsg(db_);
		Logger::log(ERROR, err.c_str());
		return false;
	}

	sqlite3_bind_int(stmt, 1, id);

	if (sqlite3_step(stmt)==SQLITE_DONE)
	{
		Logger::log(INFO, ("Student deleted with ID: " + to_string(id)).c_str());
		sqlite3_finalize(stmt);
		return true;
	}
	else
	{
		string err = "Delete failed: ";
		err += sqlite3_errmsg(db_);
		Logger::log(ERROR, err.c_str());
		sqlite3_finalize(stmt);
		return false;
	}
}

  /*
  根据 student.id 更新学生的姓名、年龄和专业
  student.id 要更新的学号
  student.name 新姓名
  student.age 新年龄
  student.major 新专业
  如果更新失败或未找到记录，会输出提示信息。
  */
bool DBHelper::updateStudent(const Students& student)
{
  
	if (!db_)
	{
		Logger::log(ERROR, "Database not opened");
		return false;
	}

	const char* sql = "UPDATE Student SET name = ?,age = ?, major = ? WHERE id = ?;";
    sqlite3_stmt* stmt = nullptr;

	if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK)
	{
		string err = "Prepare failed: ";
		err += sqlite3_errmsg(db_);
		Logger::log(ERROR, err.c_str());
		return false;
	}

	sqlite3_bind_text(stmt, 1, student.getName().c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_bind_int(stmt, 2, student.getAge());
	sqlite3_bind_text(stmt, 3, student.getMajor().c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_bind_int(stmt, 4, student.getId());
	if (sqlite3_step(stmt))
	{
		Logger::log(INFO, ("Student updated with ID: " + to_string(student.getId())).c_str());
		sqlite3_finalize(stmt);
		return true;
	}
	else
	{
		string err = "Update failed: ";
		err += sqlite3_errmsg(db_);
		Logger::log(ERROR, err.c_str());
		sqlite3_finalize(stmt);
		return false;
	}
}

    // 按姓名升序排列并显示所有学生记录
void DBHelper:: displayALLSortedByName()
{
	
	if (!db_)
	{
		Logger::log(ERROR, "Database not opened");
		return;
	}

	const char* sql = "SELECT* FROM Student ORDER BY name ASC;";
	sqlite3_stmt* stmt = nullptr;

	if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK)
	{
		string err = "Prepare failed: ";
		err += sqlite3_errmsg(db_);
		Logger::log(ERROR, err.c_str());
		return;
	}

	Logger::log(INFO, "Displaying students sorted by name");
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
	Logger::log(INFO, "Display sorted by name completed");
}

    /*
	按年龄排序并显示所有学生记录
	ascending true 表示升序，false 表示降序
	*/
void DBHelper::displayALLSortedByAge(bool ascending)
{
	if (!db_)
	{
		Logger::log(ERROR, "Database not opened");
		return;
	}

	string order = ascending ? "ASC" : "DESC";
	string sql = "SELECT* FROM Student ORDER BY age "+order+" ;";
	sqlite3_stmt* stmt = nullptr;

	if (sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
	{
		string err = "Prepare failed: ";
		err += sqlite3_errmsg(db_);
		Logger::log(ERROR, err.c_str());
		return;
	}

	Logger::log(INFO, ("Displaying students sorted by age " + order).c_str());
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

	Logger::log(INFO, "Display sorted by age completed");
	sqlite3_finalize(stmt);
}

// 显示学生人数、平均年龄等统计信息
void DBHelper::shouStatistics()
{
	
	if (!db_)
	{
		Logger::log(ERROR, "Database not opened");
		return;
	}

	const char* countSql = "SELECT COUNT(*) FROM Student;";
	const char* avgSql = "SELECT AVG(age) FROM Student;";

	sqlite3_stmt* countStmt;
	sqlite3_stmt* avgStmt;
	Logger::log(INFO, "Calculating statistics");

	if (sqlite3_prepare_v2(db_, countSql, -1, &countStmt, nullptr) != SQLITE_OK)
	{
		string err = "Failed to prepare count statement: ";
		err += sqlite3_errmsg(db_);
		Logger::log(ERROR, err.c_str());
        return;
	}
		
	if (sqlite3_step(countStmt) == SQLITE_ROW)
	{
		int total = sqlite3_column_int(countStmt, 0);
		Logger::log(INFO, ("Total students: " + to_string(total)).c_str());
	}
	sqlite3_finalize(countStmt);


	if (sqlite3_prepare_v2(db_, avgSql, -1, &avgStmt, nullptr) != SQLITE_OK)
	{
		string err = "Failed to prepare avg statement: ";
		err += sqlite3_errmsg(db_);
		Logger::log(ERROR, err.c_str());
		return;
	}
	if (sqlite3_step(avgStmt) == SQLITE_ROW)
	{
		double avgAge = sqlite3_column_double(avgStmt, 0);
		if (sqlite3_column_type(avgStmt, 0) == SQLITE_NULL) {
			Logger::log(INFO, "Average age: N/A (no students)");
		}
		else {
			Logger::log(INFO, ("Average age: " + to_string(avgAge)).c_str());
		}
	}

	Logger::log(INFO, "Statistics calculation completed");
	sqlite3_finalize(avgStmt);
}

    /*
    将 students 表的所有数据导出为 CSV 文件
    输出的 CSV 文件名
    如果数据库未打开或文件创建失败，会输出错误信息。
    */
void DBHelper::exportToCSV(const string& filename)
{
	
	if (!db_)
	{
		Logger::log(ERROR, "Database not opened");
		return;
	}

	const char* sql = "SELECT * FROM Student;";
	sqlite3_stmt* stmt;

	if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK) 
	{
		string err = "Failed to prepare statement: ";
		err += sqlite3_errmsg(db_);
		Logger::log(ERROR, err.c_str());
		return;
	}

	ofstream outFile(filename);
	if (!outFile)
	{
		Logger::log(ERROR, ("Cannot open file: " + filename).c_str());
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
	Logger::log(INFO, ("Data exported to: " + filename).c_str());
}