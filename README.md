# **Step-by-Step Process Workflow of the Bus Reservation System**

---

## **1️⃣ User Workflow (Booking Process from Start to End)**

### ✅ **Step 1: User Registration/Login**
1. User selects **"Login"** or **"Register"**.
2. If registering, the user enters:
   - **Username (unique, checked against existing usernames)**
   - **Password**
   - **Email Address (mandatory but not validated)**
   - If the username already exists, an error message is shown, and the user is asked to re-enter a new username.
   - If successful, the system stores user details in `users.txt`.

3. If logging in, the user enters:
   - **Username and Password**
   - If correct, a **random greeting** from a predefined list is displayed.
   - If incorrect, an error message appears, and the user is asked to try again.

<br />

### ✅ **Step 2: Bus Search & Selection**
4. User is prompted to enter:
   - **Source** (starting location)
   - **Destination** (ending location)

5. The system searches `buses.txt` and displays **only buses with available seats** for that route, showing:
   - **Bus Number**
   - **Departure Time**
   - **Estimated Arrival Time**
   - **Available Seats**

6. If no buses are available, an error message is displayed, and the user is redirected to enter a new route.
7. User selects a bus by entering the corresponding **bus number**.

<br />

### ✅ **Step 3: Seat Selection & Booking**
8. The system displays a **seat map** of available seats for the chosen bus.
9. User selects a seat by entering the **seat number**.
10. The system checks if the seat is **already booked**:
    - If booked, an error message is displayed, and the user is asked to choose another seat.
    - If available, the booking proceeds.

<br />

### ✅ **Step 4: Booking Confirmation & PNR Generation**
11. The system generates a **unique PNR number** for the booking.
12. Booking details are stored in `bookings.txt` with:
    - **Username**
    - **Bus Number**
    - **Seat Number**
    - **PNR Number**

13. A confirmation message with **PNR number** and **bus details** is displayed.

<br />

### ✅ **Step 5: View Booking Details**
14. User selects **"View My Bookings"** to see all bookings made using their account.
15. The system retrieves and displays booking details from `bookings.txt`.
16. If no bookings are found, an appropriate message is displayed.

<br />

### ✅ **Step 6: Error Handling for Users**
- **Wrong Login Credentials** → "Invalid username or password. Please try again."
- **No Buses Available** → "No buses found for this route. Please try again with a different source/destination."
- **Seat Already Booked** → "Seat unavailable. Please select another seat."
- **Invalid Seat Number** → "Invalid input. Please enter a valid seat number."

---

## **2️⃣ Admin Workflow (Management & Reports)**

### ✅ **Step 1: Admin Login**
1. Admin enters **username and password**.
2. If incorrect, an error message is shown, and admin must re-enter credentials.
3. If correct, a **random greeting** is displayed.

<br />

### ✅ **Step 2: Admin Panel Operations**
4. Admin selects from the following options:
   - **View Registered Users**
   - **View Bookings**
   - **Manage Buses** (Add/Remove Buses)
   - **Update Seat Availability**
   - **Generate Reports**

<br />

### ✅ **Step 3: View Registered Users**
5. Admin selects **"View Registered Users"**.
6. The system retrieves and displays a list of all registered users from `users.txt`, including:
   - **Username**
   - **Email Address**

<br />

### ✅ **Step 4: View Bookings**
7. Admin selects **"View Bookings"**.
8. The system retrieves and displays all bookings from `bookings.txt`, including:
   - **Username**
   - **PNR Number**
   - **Bus Number**
   - **Seat Number**

<br />

### ✅ **Step 5: Manage Buses**
9. Admin selects **"Manage Buses"** and chooses:
   - **Add Bus:**
     - Admin enters **route details, departure/arrival times, and seat capacity**.
     - System saves details in `buses.txt`.

   - **Remove Bus:**
     - Admin enters **bus number**.
     - If the bus exists, it is removed from `buses.txt`.
     - If the bus does not exist, an error message is displayed.

<br />

### ✅ **Step 6: Update Seat Availability**
10. Admin selects **"Update Seat Availability"**.
11. Admin enters the **bus number and seat number** to mark it as **available or booked**.
12. The system updates `buses.txt`.

<br />

### ✅ **Step 7: Generate Reports**
13. Admin selects **"Generate Reports"** and chooses a report type:
   - **User Report:** Shows all registered users with their email and total bookings.
   - **Booking Report:** Displays all bookings with bus details and PNR numbers.
   - **Bus Occupancy Report:** Shows seats booked vs. available for each bus.
   - **Revenue Report:** Calculates total revenue from bookings.

14. Reports are generated based on `users.txt`, `bookings.txt`, and `buses.txt`.
15. The system displays the report on-screen and offers an option to save it as a file.

<br />

### ✅ **Step 8: Error Handling for Admins**
- **Wrong Login Credentials** → "Invalid admin username or password."
- **Non-Existent Bus Removal** → "Error: Bus not found in the system."
- **No Users or Bookings Found** → "No data available to display."

---

## **3️⃣ System-Wide Error Handling**
- **File Not Found Errors** → If `users.txt`, `buses.txt`, or `bookings.txt` is missing, an error is displayed.
- **Invalid Inputs** → Non-numeric seat numbers, incorrect usernames, and other invalid data will prompt users to enter valid information.
- **Data Integrity Checks** → Ensuring that **no duplicate usernames** or **invalid bookings** occur.

---

This step-by-step workflow covers every aspect of the **user and admin processes**, ensuring smooth operations and robust error handling. 🚀
