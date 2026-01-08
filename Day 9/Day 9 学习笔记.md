# Day9 学习笔记

## 1. 理论学习
- 数据库 = 电子仓库，用来存数据
- 表 = 同类数据的集合（像 Excel 表）
- 行 = 一条记录，列 = 一个属性
- 主键 = 唯一编号（如 id），不能重复、不能为空
- 外键 = 指向别的表主键的编号，用来建立表间关系
- SQL = 操作数据库的语言，分 DDL（建表）、DML（增删改）、DQL（查）、DCL（权限）

## 2. 可视化工具体验（DB Browser for SQLite）
- 新建数据库文件 demo_students.db
- 创建 Students 表（id 主键，name、age、major 列）
- 插入学生数据（张三、李四、王五）
- 执行 SQL：SELECT * FROM Students;

## 3. 动手小练习
- 新建 Classes 表（class_id 主键，class_name 列）
- 插入两条班级数据（1-计算机1班，2-数学1班）
- 在 Students 表添加 class_id 列并设为外键，引用 Classes(class_id)
- 体验外键作用：不能输入不存在的班级编号（如 99）

## 4. 收获
- 直观认识了数据库、表、主键、外键
- 会用 DB Browser 建表、插数据、设外键
- 理解了外键约束保证数据一致性的意义