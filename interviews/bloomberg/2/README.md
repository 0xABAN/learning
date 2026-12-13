# School Grading System

## Background

Our school uses a small in-memory system to track students, the classrooms they are registered in, and the grade each student received per subject.

`grading.py` holds the core logic. It was written by a previous team member and has only been lightly tested.

## Grade scale

Grades are integers from **1 to 5**, and the scale is **inverted**:

| Grade | Meaning |
|-------|---------|
| 1     | Best    |
| 5     | Worst   |

## Domain model

### `Student`

- `student_id`, `name`
- `classes`: the classrooms the student is registered in (`classroom_id -> Classroom`)

### `Classroom`

- `classroom_id`, `subject`
- `students`: the students registered in it (`student_id -> Student`)

A student can sit in several classrooms, and a classroom holds many students. Both sides keep a reference to the other.

### `GradingSystem`

- `students`: registry of all students (`student_id -> Student`)
- `classrooms`: registry of all classrooms (`classroom_id -> Classroom`)
- `subject_index`: answers "what grade did this student get in this subject, and in which classroom?"

```python
# subject -> student_id -> (classroom_id, grade)
subject_index: dict[str, dict[str, tuple[str, int]]]

subject_index["Math"]["s42"]   # -> ("MATH-101-A", 2)
```

## API

### `add_student(student_id, name)`

Registers a new student.

### `add_classroom(classroom_id, subject)`

Registers a new classroom for a subject.

### `enroll(student_id, classroom_id)`

Registers a student in a classroom.

### `is_enrolled(student_id, classroom_id) -> bool`

Returns whether the student is registered in that classroom.

### `get_classroom(student_id, subject) -> Classroom | None`

Returns the classroom in which the student takes the given subject.

### `record_grade(student_id, classroom_id, grade)`

Records the student's grade for the classroom's subject.

- The student and classroom must exist.
- The student must be enrolled in the classroom.
- The grade must be a valid grade on the 1–5 scale.

### `get_grade(student_id, subject) -> int | None`

Returns the student's grade in the given subject.

## Your task

### Stage 1 — Explain

Walk us through the `GradingSystem` class: each of its members and methods, and why you think they were designed that way.

### Stage 2 — Find bugs

Identify bugs in the system by writing additional test cases. For each failure, explain the bug and its root cause.

### Stage 3 — Extend

1. Add a `Term` with `term_id`, `name`, `start` and `end`. Every classroom must belong to a term.
2. Produce a term-wide report: for a given term, list every subject taught in it with the **minimum**, **maximum** and **mean** grade.

Point out any behaviour this spec doesn't define, and check with us before deciding how it should work.

You may use the AI assistant however you like, including to write tests. Please talk through your thinking as you go.

## Out of scope

- Persistence. Everything stays in memory.
- Concurrency. Assume one request is processed at a time.
- Authentication and user accounts.
