#include <iostream>
#include <sqlite3.h>
using namespace std;

static int Callback(void* NotUsed, int argc, char** argv, char** azColName) {
    for (int i = 0; i < argc; i++) {
        cout << azColName[i] << ": " << (argv[i] ? argv[i] : "NULL") << "\t";
    }
    std::cout <<endl;
    return 0;
}

int main() {
    sqlite3* db;
    char* zErrMsg = 0;
    int rc;

    // 1. 打开数据库
    rc = sqlite3_open("students.db", &db);
    if (rc) {
        cerr << "数据库打开异常 " << sqlite3_errmsg(db) <<endl;
        return 1;
    }
   cout << "成功打开数据库\n" << endl;


   const char* sql1 = "SELECT* FROM students WHERE age>20 AND major='Mathematics'; ";
   rc = sqlite3_exec(db,sql1,Callback,0,&zErrMsg);

   if (rc != SQLITE_OK)
   {
       cerr << "查询一失败" << zErrMsg << endl;
   }
   else cout << "查询一完成" << endl;

   const char* sql2 = "SELECT* FROM students WHERE name LIKE 'A%';";
   rc = sqlite3_exec(db, sql2, Callback, 0, &zErrMsg);

   if (rc != SQLITE_OK)
   {
       cerr << "查询二失败" << zErrMsg << endl;
   }
   else cout << "查询二完成" << endl;

   const char* sql3 = "SELECT* FROM students ORDER BY major DESC, age;";
   rc = sqlite3_exec(db, sql3, Callback, 0, &zErrMsg);

   if (rc != SQLITE_OK)
   {
       cerr << "查询三失败" << zErrMsg << endl;
   }
   else cout << "查询三完成" << endl;

   const char* sql4 = "SELECT major,COUNT(*) as student_count FROM students GROUP BY major; ";
   rc = sqlite3_exec(db, sql4, Callback, 0, &zErrMsg);

   if (rc != SQLITE_OK)
   {
       cerr << "查询四失败" << zErrMsg << endl;
   }
   else cout << "查询四完成" << endl;

   const char* sql5 = "SELECT major,COUNT(*) as students_count FROM students GROUP BY major HAVING COUNT(*)>1 ORDER BY COUNT(*) ASC;";
   rc = sqlite3_exec(db, sql5, Callback, 0, &zErrMsg);

   if (rc != SQLITE_OK)
   {
       cerr << "查询五失败" << zErrMsg << endl;
   }
   else cout << "终极全功能查询完成" << endl;

   // 3. 关闭数据库
    sqlite3_close(db);
    return 0;
}