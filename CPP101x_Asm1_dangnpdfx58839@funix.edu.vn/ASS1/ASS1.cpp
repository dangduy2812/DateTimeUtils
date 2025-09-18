#include <iostream>
using namespace std;
// TC2 :Kiểm tra giá trị thời gian nhập vào hợp lệ hay không?
bool checkDate(int day, int month, int year) {
	//-Kiểm tra được năm nhỏ hơn năm hiện tại và là số dương.
	if (year > 2025 || year < 0) {
		cout << "Your year: " << year << " \n Is incorrect, please check again." << endl;
		return false;
	}
	//- Kiểm tra được các tháng trong năm
	else if (month > 12 || month < 1) {
		cout << "Your month: " << month << " \n Is incorrect, please check again." << endl;
		return false;
	}
	//- Kiểm tra được số lượng ngày trong từng tháng
	switch (month) {
	case 1: case 3: case 5: case 7: case 8: case 10: case 12:
		if (day > 31 || day < 1) {
			cout << "Your day: " << day << " is incorrect \n month " << month << "of year" << year << " only have 31 day" << endl;
			return false;
		}
		break;
	case 4: case 6: case 9: case 11:
		if (day > 30 || day < 1) {
			cout << "Your day: " << day << " is incorrect \n month " << month << "of year" << year << " only have 30 day" << endl;
			return false;
		}
		break;
		//- Kiểm tra được năm nhuận
	case 2:
		if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
			if (day > 29 || day < 1) {
				cout << "Your day: " << day << " is incorrect \n month " << month << "of year" << year << " only have 29 day" << endl;
				return false;
			}
		}
		else {
			if (day > 28 || day < 1) {
				cout << "Your day: " << day << " is incorrect \n month " << month << "of year" << year << " only have 28 day" << endl;
				return false;
			}
		}
		break;
	default:
		cout << "Something wrong with your time, please check again. " << endl;
		return false;
		break;
	}
	return true;

}
// TC2: Kiểm tra giá trị thời gian nhập vào hợp lệ hay không?
bool checkTime(int hour, int minute) {
	if (hour < 0 || hour > 23) {
		cout << "Your hour is incorrect, please check again." << endl;
		return false;
	}
	if (minute < 0 || minute > 59) {
		cout << "Your minute is incorrect, please check again." << endl;
		return false;
	}
	return true;
}

// TC3:	Xuất thông tin
// - Hiển thị thời gian theo định dạng 24 giờ
void display(int hour, int minute, int day, int month, int year) {
	cout << hour << "g:" << minute << "p, ";
	cout << "Ngay " << day << ", ";

	cout << "Thang ";
	switch (month) {
	case 1:  cout << "Mot"; break;
	case 2:  cout << "Hai"; break;
	case 3:  cout << "Ba"; break;
	case 4:  cout << "Bon"; break;
	case 5:  cout << "Nam"; break;
	case 6:  cout << "Sau"; break;
	case 7:  cout << "Bay"; break;
	case 8:  cout << "Tam"; break;
	case 9:  cout << "Chin"; break;
	case 10: cout << "Muoi"; break;
	case 11: cout << "Muoi mot"; break;
	case 12: cout << "Muoi hai"; break;
	default: cout << "Your month much be between 1 to 12"; break;
	}

	cout << ", " << year << endl;
}
// Chuyển đổi định dạng thời gian
// - Có thể chuyển đổi thời gian theo dạng 12 giờ và 24 giờ
void displayFormat12(int hour, int minute, int day, int month, int year) {
	string period = (hour >= 12) ? "PM" : "AM";
	if (hour > 12) {
		hour -= 12;
	}
	cout << hour << "g:" << minute << "p " << period;
	cout << ", Ngay " << day << ", ";
	cout << "Thang ";
	switch (month) {
	case 1:  cout << "Mot"; break;
	case 2:  cout << "Hai"; break;
	case 3:  cout << "Ba"; break;
	case 4:  cout << "Bon"; break;
	case 5:  cout << "Nam"; break;
	case 6:  cout << "Sau"; break;
	case 7:  cout << "Bay"; break;
	case 8:  cout << "Tam"; break;
	case 9:  cout << "Chin"; break;
	case 10: cout << "Muoi"; break;
	case 11: cout << "Muoi mot"; break;
	case 12: cout << "Muoi hai"; break;
	default: cout << "Your month much be between 1 to 12"; break;
	}
	cout << ", " << year << endl;
}

/// Hàm trả về số ngày trong tháng, có xử lý năm nhuận đưa xuống hàm dispalyUTC để xử lý
int getDaysInMonth(int month, int year) {
	switch (month) {
	case 1: case 3: case 5: case 7: case 8: case 10: case 12: return 31;
	case 4: case 6: case 9: case 11: return 30;
	case 2:
		if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) return 29;
		else return 28;
	default: return 0;
	}
}
// TCNC1 : Chuyển đổi thời gian theo múi giờ UTC
// Có khả năng chuyển thời gian theo đúng múi giờ
int displayUTC(int hour, int minute, int day, int month, int year, int timezone) {
	if (timezone < -12 || timezone > 12) {
		cout << "Timezone is incorrect. Please enter a value from -12 to +12." << endl;
		return 0;
	}
	// nếu quá 24 giờ thì sẽ cộng thêm 1 ngày 
	// nếu là ngày cuối cùng trong tháng thì thêm 1 tháng 
	// nếu là ngày cuối cùng trong năm thì cộng thêm 1 năm
	hour += timezone;
	if (hour >= 24) {
		hour -= 24;
		day++;

		int daysInMonth = getDaysInMonth(month, year);
		if (day > daysInMonth) {
			day = 1;
			month++;
			if (month > 12) {
				month = 1;
				year++;
			}
		}
	}
	else if (hour < 0) {
		hour += 24;
		day--;
		if (day < 1) {
			month--;
			if (month < 1) {
				month = 12;
				year--;
			}
			day = getDaysInMonth(month, year);
		}
	}

	cout << "Time after timezone adjustment (UTC ";
	if (timezone >= 0) cout << "+" << timezone;
	else cout << timezone;
	cout << "):\n";

	display(hour, minute, day, month, year);

	return 1;
}

// chạy chương trình
// TCNC2:Có thể kiểm tra dữ liệu nhập và là số hay kí tự
int main()

{	// Câu 1: Nhập dữ liệu
	// 1a .Người dùng nhập vào ngày, tháng, năm. 
	// TC1: Nhập thông tin
	//Tạo được các biến  có kiểu dữ liệu thích hợp để nhập và lưu lại giá trị.
	int day, month, year;


	// Nhập ngày 
	cout << "Enter the day: ";
	cin >> day;
	if (cin.fail()) { // TCNC2
		cout << "Invalid input! Expected a number." << endl;
		return 0;
	}

	// Nhập tháng
	cout << "Enter the month: ";
	cin >> month;
	if (cin.fail()) { // TCNC2
		cout << "Invalid input! Expected a number." << endl;
		return 0;
	}

	// Nhập năm
	cout << "Enter the year: ";
	cin >> year;
	if (cin.fail()) { // TCNC2
		cout << "Invalid input! Expected a number." << endl;
		return 0;
	}

	// 1b .Kiểm tra ngày, tháng, năm có hợp lệ hay không? 
	if (!checkDate(day, month, year)) {
		return 0;
	}

	// 1c .Nhập vào ngày và giờ của hệ thống. (Mặc định nhập theo dạng 24 giờ).
	// Nhập giờ
	int hour, minute;
	cout << "Enter hour: ";
	cin >> hour;
	if (cin.fail()) { // TCNC2
		cout << "Invalid input! Expected a number." << endl;
		return 0;
	}

	// Nhập phút
	cout << "Enter minute: ";
	cin >> minute;
	if (cin.fail()) { // TCNC2
		cout << "Invalid input! Expected a number." << endl;
		return 0;
	}

	// check thời gian
	if (!checkTime(hour, minute)) {
		return 0;
	}

	// Câu 2: Xuất dữ liệu
	display(hour, minute, day, month, year);

	// Câu 3a: Cài đặt thời gian theo định dạng 12 giờ/ 24 giờ
	cout << "Pleace chose your time format (12 or 24): ";
	int format;
	cin >> format;
	if (cin.fail()) { // TCNC2
		cout << "Invalid input! Expected a number." << endl;
		return 0;
	}
	if (format == 12) {
		displayFormat12(hour, minute, day, month, year);
	}
	else if (format == 24) {
		display(hour, minute, day, month, year);
	}
	else {
		cout << "Please only choose 12 or 24 ";
		return 0;
	}


	// câu 3b: nhập múi giờ UTC 
	int timezone;
	cout << "Please enter your UTC timezone (-12 to +12): ";
	cin >> timezone;
	if (cin.fail()) { // TCNC2
		cout << "Invalid input! Expected a number." << endl;
		return 0;
	}

	// Chuyển đổi và hiển thị UTC
	displayUTC(hour, minute, day, month, year, timezone);

	return 0;
}
