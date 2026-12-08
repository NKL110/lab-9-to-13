// Lab 9~13 실습 통합 테스트. 헤더 4개를 같은 폴더에 둔다.
#include "student.h"
#include "studentPtr.h"
#include "studentDynamicArray.h"
#include "studentUniversity.h"
#include <memory> // 스마트 포인터
#include <utility> // move
#include <vector>
#include <fstream>
#include <sstream>

namespace LeeNaKyung2593202 {

void printVectorstudentDynamicArray(const std::vector<studentDynamicArray>& v) {
    // const 참조 반복: 배열 객체를 복사하지 않고 읽기만 함
    for (const auto& a : v) a.printAll();
    // size=실제 원소 수, capacity=재할당 없이 저장 가능한 원소 수
    std::cout << "size: " << v.size() << ", capacity: " << v.capacity() << '\n';
}

// ===== Lab 11: 파일 입출력 =====
void readWritestudentDataFile(std::ifstream& fin, std::ofstream& fout) {
    std::vector<student> v; // 읽은 학생 객체를 저장
    student s;
    std::ostringstream hidden;
    // cout의 원래 버퍼 보관 후 프롬프트를 다른 버퍼에 보내기
    std::streambuf* old = std::cout.rdbuf(hidden.rdbuf());
    while (fin >> s) v.push_back(s); // 읽기 성공한 경우만 저장
    std::cout.rdbuf(old); // 원래 화면 출력 복구
    for (const auto& x : v) fout << x; // friend operator<< -> print(fout)
}

// iostream& : stringstream과 fstream 둘 다 전달 가능
void parsingstudent(std::iostream& io) {
    student s;
    if (!(io >> s)) return;
    io.clear(); // 상태 플래그를 초기화 (내용 삭제 아님)
    io.seekp(0, std::ios::end); // 끝에서 0바이트 위치, 뒤에 이어 쓰기
    io << '\n' << s;
}
void parsingStudentUniversity(std::iostream& io) {
    studentUniversity s;
    if (!(io >> s)) return;
    io.clear(); // 상태 플래그를 초기화 (내용 삭제 아님) // 상태 플래그 초기화
    io.seekp(0, std::ios::end); // 끝에서 0바이트 위치, 뒤에 이어 쓰기 // 쓰기 위치를 맨 뒤로
    io << '\n' << s;
}
} // namespace

int main() {
    using namespace LeeNaKyung2593202;
    using namespace std; // cpp의 블록 내부에서만 사용

    { // Lab 9
        cout << "\n=== Lab 9 ===\n";
        studentPtr sp1(new student("Kim", 1234567, 95));
        sp1.print();
        studentPtr sp2(sp1); // 복사 생성
        sp2.print();
        studentPtr sp3(move(sp2)); // 이동 생성
        sp2.print(); sp3.print();
        sp2 = move(sp3); // 이동 대입
        sp2.print(); sp3.print();
        sp3 = sp2; // 복사 대입
        sp3.print();

        unique_ptr<studentPtr> u1;
        // auto는 우변을 보고 타입을 추론 (unique_ptr<studentPtr>)
        auto u2 = make_unique<studentPtr>(new student("Lee",2345678,85));
        u1 = move(u2); // u2는 비게 됨, 복사는 불가능
        u1->print();

        auto s1 = make_shared<studentPtr>(new student("Park",3456789,75));
        auto s2 = s1; // 같은 객체를 공유, 새 학생 생성 아님
        cout << s1.use_count() << ' ' << s2.use_count() << '\n'; // 2 2
        weak_ptr<studentPtr> w1 = s1; // 관찰만 함: use_count 증가 X
        cout << s1.use_count() << ' ' << s2.use_count() << '\n'; // 2 2
        s1.reset(); // s1만 소유권 포기, s2가 남아 있으므로 객체 유지
        cout << s1.use_count() << ' ' << s2.use_count() << '\n'; // 0 1
        if (!w1.expired()) s1 = w1.lock(); // 객체가 살아 있으면 shared_ptr 획득
        cout << s1.use_count() << ' ' << s2.use_count() << '\n'; // 2 2
    }
    { // Lab 10
        cout << "\n=== Lab 10 ===\n";
        studentDynamicArray a(2), b(2), c(2);
        a[0] = student("Kim",1234567,90);
        a[1] = student("Lee",2345678,85);
        a.printAll();
        b = a; b.printAll();
        c = move(b); b.printAll();
        studentDynamicArray d(c); // 복사 생성
        studentDynamicArray e(move(d)); // 이동 생성
        vector<studentDynamicArray> v;
        printVectorstudentDynamicArray(v);
        v.push_back(a); // lvalue이므로 복사 생성 // 복사
        printVectorstudentDynamicArray(v);
        v.push_back(move(a)); // rvalue로 전달, 이동 생성 // 이동
        printVectorstudentDynamicArray(v);
        a.printAll();
    }
    { // Lab 11: 실습용 파일 생성 (원래 파일을 덮어쓰지 않는 별도 이름)
        cout << "\n=== Lab 11 ===\n";
        ofstream sample("lab_exam_studentData.txt");
        sample << "Kim\n1234567 90\nLee\n2345678 85\n";
        sample.close();
        // 파일을 읽기 모드로 연결
        ifstream fin("lab_exam_studentData.txt");
        if (!fin) { cout << "Input file fail\n"; return 1; }
        string fileName;
        cout << "Enter output file name: ";
        if (!(cin >> fileName)) return 1;
        if (fileName == "lab_exam_studentData.txt") return 1;
        ofstream fout(fileName); // 쓰기 모드: 기존 파일은 내용이 덮어써짐
        if (!fout) { cout << "Output file fail\n"; return 1; }
        readWritestudentDataFile(fin, fout);
        fin.close(); fout.close();
        stringstream ss("Kim\n1234567 90\n");
        parsingstudent(ss);
        cout << ss.str(); // 문자열 버퍼 전체 출력
    }
    { // Lab 12
        cout << "\n=== Lab 12 ===\n";
        studentUniversity s1;
        s1.setName("Kim"); s1.setId(1234567);
        s1.setScore(100); s1.setGrade('A'); s1.setMajor("Engineering");
        s1.print();
        studentUniversity s2("Lee",2345678,90,"Computer");
        cout << s2;
        string str = "Park\n1986543 80 Computer\n";
        stringstream ss; // 메모리 안의 문자열을 입력/출력 스트림처럼 사용
        ss << str;
        parsingStudentUniversity(ss);
        cout << ss.str(); // 문자열 버퍼 전체 출력
        ofstream sample("lab_exam_university.txt");
        sample << str; sample.close();
        fstream fs("lab_exam_university.txt");
        if (!fs) { cout << "File fail\n"; return 1; }
        parsingStudentUniversity(fs);
        fs.close();
    }
    { // Lab 13
        cout << "\n=== Lab 13 ===\n";
        studentUniversity su("Lee",1234567,100,"Engineering");
        su.print();
        student s = su; // slicing: major 사라짐
        s.print();
        studentUniversity* p3 = &su;
        p3->print();
        student* p1 = p3; // 주소만 전달: slicing 없음
        p1->print(); // virtual -> 파생 클래스 print
        student* p2 = new studentUniversity("Kim",2345678,95,"Computer");
        p2->print();
        delete p2; // virtual 소멸자 필수
        unique_ptr<student> sp = make_unique<studentUniversity>("Park",3456789,90,"Math");
        sp->print();
        vector<student> v;
        v.emplace_back("Choi",4567890,85);
        v.push_back(studentUniversity("Jung",5678901,98,"Physics"));
        for (const auto& x : v) x.print(); // slicing 발생
        // 주소만 보관하므로 객체 잘림 없음. 지역 객체의 주소는 delete하지 않음
        vector<student*> vp{&s, &su}; // 비소유 포인터
        for (auto p : vp) p->print();
        vector<student*> vd;
        vd.push_back(new student("Han",6789012,80));
        vd.push_back(new studentUniversity("Yoon",7890123,99,"Chemistry"));
        for (auto p : vd) { p->print(); delete p; }
        // 스마트 포인터 vector: 소유권 관리 및 자동 해제
        vector<unique_ptr<student>> vs;
        vs.push_back(make_unique<student>("Han",6789012,80));
        vs.push_back(make_unique<studentUniversity>("Yoon",7890123,99,"Chemistry"));
        for (const auto& x : vs) x->print(); // slicing 없음
    }
}
