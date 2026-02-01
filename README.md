# Student Management System

基于 C++17 和 SQLite3 的学生管理系统，用于研究生复试演示。

## 功能特性

- 添加 / 删除 / 修改 / 查询学生信息  
- 按年龄排序  
- 统计学生人数及平均年龄  
- 支持 CSV 格式导出  
- 简单的日志记录系统
## 技术栈

- C++17
- SQLite3（C 接口）
- Visual Studio 2022

## 运行方法

1. 使用 Visual Studio 2022 打开项目；
2. 编译并运行；
3. 根据控制台菜单提示进行操作。

## 项目结构（部分）

- `main.cpp`：程序入口与主菜单  
- `Student.*`：学生类定义与实现  
- `DBHelper.*`：SQLite 数据库操作封装  
- `StudentManager.*`：业务逻辑封装  
- `Logger.*`：日志功能

## 开发与提交记录

本项目按照 40 天学习计划逐步开发，从第 1 天环境搭建到第 36 天上云托管，完整记录了学习与实践过程。

## 致谢

参考 [Karan/Projects](https://github.com/karan/Projects) 中的学生管理系统思路进行设计与实现。

## License

本项目仅用于学习与展示，采用 MIT License。
