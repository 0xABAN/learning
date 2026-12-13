class Student:
    def __init__(self, student_id: str, name: str):
        self.student_id = student_id
        self.name = name
        self.classes: dict[str, "Classroom"] = {}   # classroom_id -> Classroom

class Classroom:
    def __init__(self, classroom_id: str, subject: str):
        self.classroom_id = classroom_id
        self.subject = subject
        self.students: dict[str, Student] = {}     # student_id -> Student

class GradingSystem:
    MIN_GRADE, MAX_GRADE = 1, 5                    # 1 = best, 5 = worst

    def __init__(self):
        self.students: dict[str, Student] = {}
        self.classrooms: dict[str, Classroom] = {}
        self.subject_index: dict[str, dict[str, tuple[str, int]]] = {}

    def add_student(self, student_id, name): ...
    def add_classroom(self, classroom_id, subject): ...
    def enroll(self, student_id, classroom_id): ...
    def is_enrolled(self, student_id, classroom_id) -> bool: ...
    def get_classroom(self, student_id, subject) -> Classroom | None: ...
    def record_grade(self, student_id, classroom_id, grade): ...
    def get_grade(self, student_id, subject) -> int | None: ...
