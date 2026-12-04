
import streamlit as st
import pandas as pd

st.set_page_config(
    page_title="Student Attendance System",
    page_icon="🎓",
    layout="wide"
)

st.title("🎓 Student Attendance Management System")
st.write("Manage student details and attendance easily.")

if "students" not in st.session_state:
    st.session_state.students = []

if "attendance" not in st.session_state:
    st.session_state.attendance = []

st.sidebar.title("Navigation")

menu = st.sidebar.radio(
    "Choose an option",
    ["Dashboard", "Register Student", "Mark Attendance", "View Records"]
)

if menu == "Dashboard":
    st.subheader("Dashboard")

    col1, col2 = st.columns(2)

    with col1:
        st.metric("Total Students", len(st.session_state.students))

    with col2:
        st.metric("Attendance Records", len(st.session_state.attendance))

elif menu == "Register Student":
    st.subheader("Register New Student")

    with st.form("student_form"):
        name = st.text_input("Student Name")
        roll = st.text_input("Roll Number")

        submit = st.form_submit_button("Register Student")

        if submit:
            if name and roll:
                if any(s["Roll Number"] == roll for s in st.session_state.students):
                    st.error("Roll number already exists.")
                else:
                    st.session_state.students.append({
                        "Name": name,
                        "Roll Number": roll
                    })
                    st.success("Student registered successfully!")
            else:
                st.warning("Please enter all details.")

elif menu == "Mark Attendance":
    st.subheader("Mark Student Attendance")

    if st.session_state.students:
        student_options = {
            f'{s["Name"]} ({s["Roll Number"]})': s
            for s in st.session_state.students
        }

        selected = st.selectbox(
            "Select Student",
            list(student_options.keys())
        )

        status = st.radio(
            "Attendance Status",
            ["Present", "Absent"]
        )

        if st.button("Submit Attendance"):
            student = student_options[selected]

            st.session_state.attendance.append({
                "Name": student["Name"],
                "Roll Number": student["Roll Number"],
                "Status": status
            })

            st.success("Attendance marked successfully!")
    else:
        st.info("Please register students first.")

elif menu == "View Records":
    st.subheader("Student Records")

    if st.session_state.students:
        st.dataframe(
            pd.DataFrame(st.session_state.students),
            use_container_width=True
        )
    else:
        st.info("No students registered yet.")

    st.subheader("Attendance Records")

    if st.session_state.attendance:
        df = pd.DataFrame(st.session_state.attendance)
        st.dataframe(df, use_container_width=True)

        st.download_button(
            "Download Attendance CSV",
            df.to_csv(index=False),
            "attendance.csv",
            "text/csv"
        )
    else:
        st.info("No attendance records available.")
