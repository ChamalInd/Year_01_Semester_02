import tkinter as tk
from tkinter import ttk, messagebox
import mysql.connector


def get_connection():
    connection = mysql.connector.connect(
        host="localhost", user="root", password="", database="student_management"
    )
    return connection


def test_connection():
    try:
        connection = get_connection()
        if connection.is_connected():
            print("Database connected successfully!")
        connection.close()
    except mysql.connector.Error as error:
        print("Database connection failed:", error)


def add_student():
    name = name_entry.get()
    email = email_entry.get()
    course = course_entry.get()
    if not name or not email or not course:
        messagebox.showwarning("Warning", "Please fill in all fields.")
        return
    try:
        connection = get_connection()
        cursor = connection.cursor()
        query = """
            INSERT INTO students
            (full_name, email, course)
            VALUES (%s, %s, %s)
        """
        values = (name, email, course)
        cursor.execute(query, values)
        connection.commit()
        messagebox.showinfo("Success", "Student added successfully!")
        cursor.close()
        connection.close()
        clear_fields()
        view_students()
    except mysql.connector.Error as error:
        messagebox.showerror("Database Error", str(error))


def view_students():
    try:
        connection = get_connection()
        cursor = connection.cursor()
        cursor.execute("SELECT * FROM students")
        records = cursor.fetchall()
        for item in student_table.get_children():
            student_table.delete(item)
        for row in records:
            student_table.insert("", "end", values=row)
        cursor.close()
        connection.close()
    except mysql.connector.Error as error:
        messagebox.showerror("Database Error", str(error))


def update_student():
    student_id = id_entry.get()
    name = name_entry.get()
    email = email_entry.get()
    course = course_entry.get()
    if not student_id:
        messagebox.showwarning("Warning", "Please select a student to update.")
        return
    if not name or not email or not course:
        messagebox.showwarning("Warning", "Please fill in all fields.")
        return
    try:
        connection = get_connection()
        cursor = connection.cursor()
        query = """
        UPDATE students
        SET full_name = %s,
        email = %s,
        course = %s
        WHERE student_id = %s
        """
        values = (name, email, course, student_id)
        cursor.execute(query, values)
        connection.commit()
        if cursor.rowcount > 0:
            messagebox.showinfo("Success", "Student updated successfully!")
        else:
            messagebox.showinfo(
                "Information",
                "No changes were made. The student may not "
                "exist, or the details are the same as before.",
            )
        cursor.close()
        connection.close()
        clear_fields()
        view_students()
    except mysql.connector.Error as error:
        messagebox.showerror("Database Error", str(error))


def delete_student():
    student_id = id_entry.get()
    if not student_id:
        messagebox.showwarning("Warning", "Please select a student to delete.")
        return
    confirm = messagebox.askyesno(
        "Confirm Deletion", "Are you sure you want to delete this student?"
    )
    if not confirm:
        return
    try:
        connection = get_connection()
        cursor = connection.cursor()
        query = """
        DELETE FROM students
        WHERE student_id = %s
        """
        cursor.execute(query, (student_id,))
        connection.commit()
        if cursor.rowcount > 0:
            messagebox.showinfo("Success", "Student deleted successfully!")
        else:
            messagebox.showinfo("Information", "Student record not found.")
        cursor.close()
        connection.close()
        clear_fields()
        view_students()
    except mysql.connector.Error as error:
        messagebox.showerror("Database Error", str(error))


def select_student(event):
    selected_item = student_table.selection()
    if selected_item:
        values = student_table.item(selected_item[0], "values")
    id_entry.delete(0, tk.END)
    name_entry.delete(0, tk.END)
    email_entry.delete(0, tk.END)
    course_entry.delete(0, tk.END)
    id_entry.insert(0, values[0])
    name_entry.insert(0, values[1])
    email_entry.insert(0, values[2])
    course_entry.insert(0, values[3])

def clear_fields():
    id_entry.delete(0, tk.END)
    name_entry.delete(0, tk.END)
    email_entry.delete(0, tk.END)
    course_entry.delete(0, tk.END)


root = tk.Tk()
root.title("Student Management System")
root.geometry("750x500")

# Student ID
tk.Label(root, text="Student ID").pack()
id_entry = tk.Entry(root)
id_entry.pack()
# Full Name
tk.Label(root, text="Full Name").pack()
name_entry = tk.Entry(root)
name_entry.pack()
# Email
tk.Label(root, text="Email").pack()
email_entry = tk.Entry(root)
email_entry.pack()
# Course
tk.Label(root, text="Course").pack()
course_entry = tk.Entry(root)
course_entry.pack()

add_button = tk.Button(root, text="Add Student", command=add_student)
update_button = tk.Button(root, text="Update Student", command=update_student)
delete_button = tk.Button(root, text="Delete Student", command=delete_student)
view_button = tk.Button(root, text="View Students", command=view_students)

add_button.pack()
update_button.pack()
delete_button.pack()
view_button.pack()

columns = ("ID", "Name", "Email", "Course")
student_table = ttk.Treeview(root, columns=columns, show="headings")
for column in columns:
    student_table.heading(column, text=column)
student_table.pack(fill="both", expand=True)
student_table.bind("<<TreeviewSelect>>", select_student)

view_students()
root.mainloop()
