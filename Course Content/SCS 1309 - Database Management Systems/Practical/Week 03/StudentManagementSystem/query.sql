CREATE DATABASE IF NOT EXISTS student_management;
CREATE TABLE IF NOT EXISTS students (
student_id INT AUTO_INCREMENT PRIMARY KEY,
full_name VARCHAR(100) NOT NULL,
email VARCHAR(120) NOT NULL UNIQUE,
course VARCHAR(80) NOT NULL
);
INSERT INTO students (full_name, email, course) VALUES
('John Smith','john@gmail.com','Computer Science'),
('Emma Wilson','emma@gmail.com', 'Information Systems'),
('David Brown','david@gmail.com', 'Software Engineering');
SELECT * FROM students;