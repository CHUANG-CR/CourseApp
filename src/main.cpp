#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "CourseApp.h"
#include "course/Course.h"
#include "record/Record.h"
#include "student/Student.h"
#include "teacher/Teacher.h"
#include "utils/Utility.h"

using namespace std;

// 全域變數來儲存學生、老師、課程、選課紀錄的資料
vector<Student> students;
vector<Teacher> teachers;
vector<Course> courses;
vector<Record> records;

namespace {

bool studentExists(const string& studentId)
{
	return any_of(students.begin(), students.end(), [&studentId](const Student& student) {
		return student.getStudentId() == studentId;
	});
}

bool courseExists(const string& courseId)
{
	return any_of(courses.begin(), courses.end(), [&courseId](const Course& course) {
		return course.getCourseId() == courseId;
	});
}

bool teacherExists(const string& teacherId)
{
	return any_of(teachers.begin(), teachers.end(), [&teacherId](const Teacher& teacher) {
		return teacher.getTeacherId() == teacherId;
	});
}

bool recordExists(const string& studentId, const string& courseId)
{
	return any_of(records.begin(), records.end(), [&studentId, &courseId](const Record& record) {
		return record.getStudentId() == studentId && record.getCourseId() == courseId;
	});
}

vector<Course> selectTeachingCourses()
{
	vector<Course> selectedCourses;
	if (courses.empty()) {
		cout << "目前系統中沒有任何課程可供指派。" << endl;
		return selectedCourses;
	}

	cout << "目前可指派的課程列表：" << endl;
	for (const auto& course : courses) {
		cout << "  " << course.getCourseId() << " - " << course.getCourseName() << endl;
	}

	while (true) {
		string courseId = Utility::readNonEmptyLine("請輸入要指派的課程編號 (輸入 0 結束): ");
		if (courseId.empty() || courseId == "0") {
			break;
		}

		auto courseIt = find_if(courses.begin(), courses.end(), [&courseId](const Course& course) {
			return course.getCourseId() == courseId;
		});
		if (courseIt == courses.end()) {
			cout << "找不到課程編號為 " << courseId << " 的課程，請重新輸入。" << endl;
			continue;
		}

		bool alreadyAdded = any_of(selectedCourses.begin(), selectedCourses.end(), [&courseId](const Course& course) {
			return course.getCourseId() == courseId;
		});
		if (alreadyAdded) {
			cout << "課程 " << courseId << " 已在授課清單中，請勿重複加入。" << endl;
			continue;
		}

		selectedCourses.push_back(*courseIt);
		cout << "已加入課程: " << courseIt->getCourseId() << " - " << courseIt->getCourseName() << endl;
	}

	return selectedCourses;
}

} // namespace

int main()
{
	initializeData();
	displayMenu();
	return 0;
}

void initializeData()
{
	// 新增5筆課程資料
	courses.push_back(Course("C001", "C++ Programming", "這門課程教授C++程式語言"));
	courses.push_back(Course("C002", "Java Programming", "這門課程教授Java程式語言"));
	courses.push_back(Course("C003", "Python Programming", "這門課程教授Python程式語言"));
	courses.push_back(Course("C004", "C# Programming", "這門課程教授C#程式語言"));
	courses.push_back(Course("C005", "Visual Basic Programming", "這門課程教授Visual Basic程式語言"));

	// 新增5筆學生資料
	students.push_back(Student("I001", "陳", "小明", "男", "1999-01-01", "S001", Department::ComputerScience, ClassName::_1A));
	students.push_back(Student("I002", "林", "小華", "男", "1999-02-02", "S002", Department::ElectricalEngineering, ClassName::_1A));
	students.push_back(Student("I003", "黃", "小美", "女", "1999-03-03", "S003", Department::InformationManagement, ClassName::_1B));
	students.push_back(Student("I004", "張", "小強", "男", "1999-04-04", "S004", Department::ComputerScience, ClassName::_2A));
	students.push_back(Student("I005", "李", "小花", "女", "1999-05-05", "S005", Department::ElectronicEngineering, ClassName::_2B));

	// 新增2筆老師資料
	vector<Course> teacher1_courses = { courses[0], courses[1], courses[2] };
	teachers.push_back(Teacher("I101", "王", "大富", "男", "1980-7-1", "T001", Department::ComputerScience, ClassName::_1A, teacher1_courses));
	vector<Course> teacher2_courses = { courses[3], courses[4] };
	teachers.push_back(Teacher("I102", "李", "大貴", "男", "1985-5-5", "T002", Department::InformationManagement, ClassName::_1B, teacher2_courses));

	// 新增10筆選課紀錄
	records.push_back(Record("S001", "C001"));
	records.push_back(Record("S001", "C002"));
	records.push_back(Record("S002", "C001"));
	records.push_back(Record("S002", "C003"));
	records.push_back(Record("S003", "C002"));
	records.push_back(Record("S003", "C003"));
	records.push_back(Record("S004", "C003"));
	records.push_back(Record("S004", "C004"));
	records.push_back(Record("S005", "C004"));
	records.push_back(Record("S005", "C005"));
}

void displayMenu()
{
	int choice = -1;
	do {
		Utility::clearScreen();
		cout << "=========================" << endl;
		cout << "01. 列出學生資料" << endl;
		cout << "02. 列出課程資料" << endl;
		cout << "03. 列出教師資料" << endl;
		cout << "04. 列出選課紀錄" << endl;
		cout << "05. 查詢學生資料" << endl;
		cout << "06. 查詢課程資料" << endl;
		cout << "07. 查詢教師資料" << endl;
		cout << "08. 查詢選課紀錄" << endl;
		cout << "09. 新增學生資料" << endl;
		cout << "10. 新增課程資料" << endl;
		cout << "11. 新增教師資料" << endl;
		cout << "12. 新增選課紀錄" << endl;
		cout << "13. 刪除學生資料" << endl;
		cout << "14. 刪除課程資料" << endl;
		cout << "15. 刪除教師資料" << endl;
		cout << "16. 刪除選課紀錄" << endl;
		cout << "17. 修改學生資料" << endl;
		cout << "18. 修改課程資料" << endl;
		cout << "19. 修改教師資料" << endl;
		cout << "20. 保存選課紀錄到文件" << endl;
		cout << "=========================" << endl;
		cout << "0. 退出" << endl;

		if (!Utility::readInt("請選擇操作: ", choice)) {
			break;
		}

		switch (choice) {
		case 1:
			cout << "列出學生資料" << endl;
			listStudents();
			Utility::pauseScreen();
			break;
		case 2:
			cout << "列出課程資料" << endl;
			listCourses();
			Utility::pauseScreen();
			break;
		case 3:
			cout << "列出教師資料" << endl;
			listTeachers();
			Utility::pauseScreen();
			break;
		case 4:
			cout << "列出選課紀錄" << endl;
			listRecords();
			Utility::pauseScreen();
			break;
		case 5:
			cout << "查詢學生資料" << endl;
			queryStudent();
			Utility::pauseScreen();
			break;
		case 6:
			cout << "查詢課程資料" << endl;
			queryCourse();
			Utility::pauseScreen();
			break;
		case 7:
			cout << "查詢教師資料" << endl;
			queryTeacher();
			Utility::pauseScreen();
			break;
		case 8:
			cout << "查詢選課紀錄" << endl;
			queryRecord();
			Utility::pauseScreen();
			break;
		case 9:
			cout << "新增學生資料" << endl;
			addStudent();
			Utility::pauseScreen();
			break;
		case 10:
			cout << "新增課程資料" << endl;
			addCourse();
			Utility::pauseScreen();
			break;
		case 11:
			cout << "新增教師資料" << endl;
			addTeacher();
			Utility::pauseScreen();
			break;
		case 12:
			cout << "新增選課紀錄" << endl;
			addRecord();
			Utility::pauseScreen();
			break;
		case 13:
			cout << "刪除學生資料" << endl;
			deleteStudent();
			Utility::pauseScreen();
			break;
		case 14:
			cout << "刪除課程資料" << endl;
			deleteCourse();
			Utility::pauseScreen();
			break;
		case 15:
			cout << "刪除教師資料" << endl;
			deleteTeacher();
			Utility::pauseScreen();
			break;
		case 16:
			cout << "刪除選課紀錄" << endl;
			deleteRecord();
			Utility::pauseScreen();
			break;
		case 17:
			cout << "修改學生資料" << endl;
			updateStudent();
			Utility::pauseScreen();
			break;
		case 18:
			cout << "修改課程資料" << endl;
			updateCourse();
			Utility::pauseScreen();
			break;
		case 19:
			cout << "修改教師資料" << endl;
			updateTeacher();
			Utility::pauseScreen();
			break;
		case 20:
			cout << "保存選課紀錄到文件" << endl;
			saveRecordsToFile("data/records.txt");
			Utility::pauseScreen();
			break;
		case 0:
			cout << "退出" << endl;
			break;
		default:
			cout << "無效選擇，請輸入 0 到 20 之間的數字。" << endl;
			Utility::pauseScreen();
			break;
		}
	} while (choice != 0);
}

void listStudents()
{
	cout << "學生資料總共有" << students.size() << "筆" << endl;
	cout << "----------------" << endl;
	for (const auto& student : students) {
		student.display();
		cout << endl;
	}
	cout << endl;
}

void listCourses()
{
	cout << "課程資料總共有" << courses.size() << "筆" << endl;
	cout << "----------------" << endl;
	for (const auto& course : courses) {
		course.display();
		cout << endl;
	}
	cout << endl;
}

void listTeachers()
{
	cout << "教師資料總共有" << teachers.size() << "筆" << endl;
	cout << "----------------" << endl;
	for (const auto& teacher : teachers) {
		teacher.display();
		cout << endl;
	}
	cout << endl;
}

void listRecords()
{
	cout << "選課紀錄總共有" << records.size() << "筆" << endl;
	cout << "----------------" << endl;
	for (const auto& record : records) {
		record.display();
		cout << endl;
	}
	cout << endl;
}

void queryStudent()
{
	string studentId = Utility::readNonEmptyLine("請輸入學號: ");
	if (studentId.empty()) {
		return;
	}

	bool found = false;
	for (const auto& student : students) {
		if (student.getStudentId() == studentId) {
			student.display();
			found = true;
			break;
		}
	}
	if (!found) {
		cout << "找不到學號為 " << studentId << " 的學生" << endl;
	}
}

void queryCourse()
{
	string courseId = Utility::readNonEmptyLine("請輸入課程編號: ");
	if (courseId.empty()) {
		return;
	}

	bool found = false;
	for (const auto& course : courses) {
		if (course.getCourseId() == courseId) {
			course.display();
			found = true;
			break;
		}
	}
	if (!found) {
		cout << "找不到課程編號為 " << courseId << " 的課程" << endl;
	}
}

void queryTeacher()
{
	string teacherId = Utility::readNonEmptyLine("請輸入教師編號: ");
	if (teacherId.empty()) {
		return;
	}

	bool found = false;
	for (const auto& teacher : teachers) {
		if (teacher.getTeacherId() == teacherId) {
			teacher.display();
			found = true;
			break;
		}
	}
	if (!found) {
		cout << "找不到教師編號為 " << teacherId << " 的教師" << endl;
	}
}

void queryRecord()
{
	int recordId = 0;
	if (!Utility::readInt("請輸入選課紀錄編號: ", recordId)) {
		return;
	}

	bool found = false;
	for (const auto& record : records) {
		if (record.getRecordId() == recordId) {
			record.display();
			found = true;
			break;
		}
	}
	if (!found) {
		cout << "找不到選課紀錄編號為 " << recordId << " 的選課紀錄" << endl;
	}
}

void addStudent()
{
	string studentId = Utility::readNonEmptyLine("學號: ");
	if (studentId.empty()) {
		return;
	}
	if (studentExists(studentId)) {
		cout << "學號 " << studentId << " 已存在，無法重複新增。" << endl;
		return;
	}

	string id = Utility::readNonEmptyLine("身分證字號: ");
	string lastName = Utility::readNonEmptyLine("姓: ");
	string firstName = Utility::readNonEmptyLine("名: ");
	string gender = Utility::readNonEmptyLine("性別: ");
	string birthDate = Utility::readNonEmptyLine("生日 (例如 YYYY-MM-DD): ");

	Department department;
	ClassName className;
	if (!Utility::selectDepartment(department) || !Utility::selectClassName(className)) {
		return;
	}

	students.push_back(Student(id, lastName, firstName, gender, birthDate, studentId, department, className));
	cout << "學生資料新增成功！" << endl;
}

void addCourse()
{
	string courseId = Utility::readNonEmptyLine("課程編號: ");
	if (courseId.empty()) {
		return;
	}
	if (courseExists(courseId)) {
		cout << "課程編號 " << courseId << " 已存在，無法重複新增。" << endl;
		return;
	}

	string courseName = Utility::readNonEmptyLine("課程名稱: ");
	string courseDescription = Utility::readNonEmptyLine("課程描述: ");

	courses.push_back(Course(courseId, courseName, courseDescription));
	cout << "課程資料新增成功！" << endl;
}

void addTeacher()
{
	string teacherId = Utility::readNonEmptyLine("教師編號: ");
	if (teacherId.empty()) {
		return;
	}
	if (teacherExists(teacherId)) {
		cout << "教師編號 " << teacherId << " 已存在，無法重複新增。" << endl;
		return;
	}

	string id = Utility::readNonEmptyLine("身分證字號: ");
	string lastName = Utility::readNonEmptyLine("姓: ");
	string firstName = Utility::readNonEmptyLine("名: ");
	string gender = Utility::readNonEmptyLine("性別: ");
	string birthDate = Utility::readNonEmptyLine("生日 (例如 YYYY-MM-DD): ");

	Department department;
	ClassName className;
	if (!Utility::selectDepartment(department) || !Utility::selectClassName(className)) {
		return;
	}

	vector<Course> teachingCourses = selectTeachingCourses();
	teachers.push_back(Teacher(id, lastName, firstName, gender, birthDate, teacherId, department, className, teachingCourses));
	cout << "教師資料新增成功！" << endl;
}

void addRecord()
{
	string studentId = Utility::readNonEmptyLine("請輸入學號: ");
	if (studentId.empty()) {
		return;
	}
	if (!studentExists(studentId)) {
		cout << "找不到學號為 " << studentId << " 的學生，無法新增選課紀錄。" << endl;
		return;
	}

	string courseId = Utility::readNonEmptyLine("請輸入課程編號: ");
	if (courseId.empty()) {
		return;
	}
	if (!courseExists(courseId)) {
		cout << "找不到課程編號為 " << courseId << " 的課程，無法新增選課紀錄。" << endl;
		return;
	}

	if (recordExists(studentId, courseId)) {
		cout << "學生 " << studentId << " 已選修課程 " << courseId << "，無法重複選課。" << endl;
		return;
	}

	records.push_back(Record(studentId, courseId));
	cout << "選課紀錄新增成功！紀錄編號: " << records.back().getRecordId() << endl;
}

void deleteStudent()
{
	string studentId = Utility::readNonEmptyLine("請輸入欲刪除的學號: ");
	if (studentId.empty()) {
		return;
	}

	auto it = find_if(students.begin(), students.end(), [&studentId](const Student& student) {
		return student.getStudentId() == studentId;
	});
	if (it == students.end()) {
		cout << "找不到學號為 " << studentId << " 的學生" << endl;
		return;
	}

	students.erase(it);

	size_t beforeCount = records.size();
	records.erase(
		remove_if(records.begin(), records.end(), [&studentId](const Record& record) {
			return record.getStudentId() == studentId;
		}),
		records.end());
	size_t removedRecords = beforeCount - records.size();

	cout << "已刪除學號為 " << studentId << " 的學生資料。";
	if (removedRecords > 0) {
		cout << "（同時移除 " << removedRecords << " 筆關聯選課紀錄）";
	}
	cout << endl;
}

void deleteCourse()
{
	string courseId = Utility::readNonEmptyLine("請輸入欲刪除的課程編號: ");
	if (courseId.empty()) {
		return;
	}

	auto it = find_if(courses.begin(), courses.end(), [&courseId](const Course& course) {
		return course.getCourseId() == courseId;
	});
	if (it == courses.end()) {
		cout << "找不到課程編號為 " << courseId << " 的課程" << endl;
		return;
	}

	courses.erase(it);

	size_t beforeCount = records.size();
	records.erase(
		remove_if(records.begin(), records.end(), [&courseId](const Record& record) {
			return record.getCourseId() == courseId;
		}),
		records.end());
	size_t removedRecords = beforeCount - records.size();

	size_t updatedTeachers = 0;
	for (auto& teacher : teachers) {
		vector<Course> teacherCourses = teacher.getCourses();
		size_t oldSize = teacherCourses.size();
		teacherCourses.erase(
			remove_if(teacherCourses.begin(), teacherCourses.end(), [&courseId](const Course& course) {
				return course.getCourseId() == courseId;
			}),
			teacherCourses.end());
		if (teacherCourses.size() != oldSize) {
			teacher.setCourses(teacherCourses);
			++updatedTeachers;
		}
	}

	cout << "已刪除課程編號為 " << courseId << " 的課程資料。";
	if (removedRecords > 0) {
		cout << "（同時移除 " << removedRecords << " 筆關聯選課紀錄）";
	}
	if (updatedTeachers > 0) {
		cout << "（已同步更新 " << updatedTeachers << " 位教師的授課清單）";
	}
	cout << endl;
}

void deleteTeacher()
{
	string teacherId = Utility::readNonEmptyLine("請輸入欲刪除的教師編號: ");
	if (teacherId.empty()) {
		return;
	}

	auto it = find_if(teachers.begin(), teachers.end(), [&teacherId](const Teacher& teacher) {
		return teacher.getTeacherId() == teacherId;
	});
	if (it == teachers.end()) {
		cout << "找不到教師編號為 " << teacherId << " 的教師" << endl;
		return;
	}

	teachers.erase(it);
	cout << "已刪除教師編號為 " << teacherId << " 的教師資料。" << endl;
}

void deleteRecord()
{
	int recordId = 0;
	if (!Utility::readInt("請輸入欲刪除的選課紀錄編號: ", recordId)) {
		return;
	}

	auto it = find_if(records.begin(), records.end(), [recordId](const Record& record) {
		return record.getRecordId() == recordId;
	});
	if (it == records.end()) {
		cout << "找不到選課紀錄編號為 " << recordId << " 的選課紀錄" << endl;
		return;
	}

	records.erase(it);
	cout << "已刪除選課紀錄編號為 " << recordId << " 的選課紀錄。" << endl;
}

void updateStudent()
{
	string studentId = Utility::readNonEmptyLine("請輸入欲修改的學號: ");
	if (studentId.empty()) {
		return;
	}

	for (auto& student : students) {
		if (student.getStudentId() == studentId) {
			cout << "目前學生資料：" << endl;
			student.display();
			cout << "----------------" << endl;

			Department department;
			ClassName className;
			if (!Utility::selectDepartment(department) || !Utility::selectClassName(className)) {
				return;
			}

			student.setDepartment(department);
			student.setClassName(className);
			cout << "學生資料修改成功！" << endl;
			return;
		}
	}

	cout << "找不到學號為 " << studentId << " 的學生" << endl;
}

void updateCourse()
{
	string courseId = Utility::readNonEmptyLine("請輸入欲修改的課程編號: ");
	if (courseId.empty()) {
		return;
	}

	for (auto& course : courses) {
		if (course.getCourseId() == courseId) {
			cout << "目前課程資料：" << endl;
			course.display();
			cout << "----------------" << endl;

			string newName = Utility::readNonEmptyLine("新的課程名稱: ");
			string newDescription = Utility::readNonEmptyLine("新的課程描述: ");

			course.setCourseName(newName);
			course.setCourseDescription(newDescription);

			// 同步更新教師授課清單內的課程資訊
			for (auto& teacher : teachers) {
				vector<Course> teacherCourses = teacher.getCourses();
				bool modified = false;
				for (auto& taughtCourse : teacherCourses) {
					if (taughtCourse.getCourseId() == courseId) {
						taughtCourse.setCourseName(newName);
						taughtCourse.setCourseDescription(newDescription);
						modified = true;
					}
				}
				if (modified) {
					teacher.setCourses(teacherCourses);
				}
			}

			cout << "課程資料修改成功！" << endl;
			return;
		}
	}

	cout << "找不到課程編號為 " << courseId << " 的課程" << endl;
}

void updateTeacher()
{
	string teacherId = Utility::readNonEmptyLine("請輸入欲修改的教師編號: ");
	if (teacherId.empty()) {
		return;
	}

	for (auto& teacher : teachers) {
		if (teacher.getTeacherId() == teacherId) {
			cout << "目前教師資料：" << endl;
			teacher.display();
			cout << "----------------" << endl;

			Department department;
			ClassName className;
			if (!Utility::selectDepartment(department) || !Utility::selectClassName(className)) {
				return;
			}

			teacher.setDepartment(department);
			teacher.setClassName(className);

			if (Utility::readYesNo("是否要更新教師所授課程？(y/n): ")) {
				teacher.setCourses(selectTeachingCourses());
			}

			cout << "教師資料修改成功！" << endl;
			return;
		}
	}

	cout << "找不到教師編號為 " << teacherId << " 的教師" << endl;
}

void saveRecordsToFile(const string& filename)
{
	filesystem::path filePath(filename);
	if (filePath.has_parent_path()) {
		error_code ec;
		filesystem::create_directories(filePath.parent_path(), ec);
	}

	ofstream outFile(filename);
	if (!outFile) {
		cerr << "無法打開文件: " << filename << endl;
		return;
	}

	for (const auto& record : records) {
		// 查找學生
		auto studentIt = find_if(students.begin(), students.end(), [&record](const Student& student) {
			return student.getStudentId() == record.getStudentId();
		});

		// 查找課程
		auto courseIt = find_if(courses.begin(), courses.end(), [&record](const Course& course) {
			return course.getCourseId() == record.getCourseId();
		});

		if (studentIt != students.end() && courseIt != courses.end()) {
			outFile << "選課紀錄編號: " << record.getRecordId() << endl;
			outFile << "選課日期: " << record.getRecordDate() << endl;
			outFile << "學生資料:" << endl;
			outFile << "----------------" << endl;
			outFile << "學號: " << studentIt->getStudentId() << endl;
			outFile << "姓名: " << studentIt->getLastName() << studentIt->getFirstName() << endl;
			outFile << "性別: " << studentIt->getGender() << endl;
			outFile << "生日: " << studentIt->getBirthDate() << endl;
			outFile << "科系: " << Utility::toString(studentIt->getDepartment()) << endl;
			outFile << "班級: " << Utility::toString(studentIt->getClassName()) << endl;
			outFile << "----------------" << endl;
			outFile << "課程資料:" << endl;
			outFile << "----------------" << endl;
			outFile << "課程編號: " << courseIt->getCourseId() << endl;
			outFile << "課程名稱: " << courseIt->getCourseName() << endl;
			outFile << "課程描述: " << courseIt->getCourseDescription() << endl;
			outFile << "===================" << endl;
			outFile << endl;
		}
	}

	outFile.close();
	cout << "選課紀錄已保存到文件: " << filename << endl;
}
