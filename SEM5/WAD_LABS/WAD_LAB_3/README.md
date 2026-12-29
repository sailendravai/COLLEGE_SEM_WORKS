# WAD Lab 3

A JavaScript lab assignment containing four practical web development exercises implemented with HTML, CSS, and JavaScript.

## Introduction

This project was developed as part of a JavaScript lab assignment. It demonstrates basic arithmetic operations, DOM manipulation, form validation, and browser Local Storage in a single HTML file.

## Technologies Used

- **HTML5** - Defines the structure of the webpage.
- **CSS3** - Provides styling through internal CSS.
- **JavaScript** - Implements functionality and dynamic behavior through internal JavaScript.
- **Local Storage** - Stores registered user information in the browser.

## Project Structure

```text
WAD_LAB_3/
├── index.html
└── README.md
```

All HTML, CSS, and JavaScript are included in `index.html` using internal `<style>` and `<script>` elements.

## Features

### Q1: Simple Calculator

A calculator that performs basic arithmetic operations using two numbers entered by the user.

- Number 1 and Number 2 input fields
- Add, subtract, multiply, and divide buttons
- Display of the calculated result
- Validation for empty input fields

**JavaScript concepts:** Variables, functions, DOM manipulation, event handling, conditional statements, and arithmetic operators.

### Q2: DOM Manipulation - Text and Style Changer

A DOM manipulation example that updates text and styles without refreshing the page.

- Displays the default text: `Welcome to JavaScript Lab!`
- Updates paragraph text from an input field
- Toggles paragraph text color between black and red
- Applies changes dynamically

**JavaScript concepts:** DOM selection, `getElementById()`, `innerText`, event handling, and CSS style manipulation.

### Q3: Registration Form with Validation

A registration form that validates user information before submission.

**Form fields:**

- Full Name
- Email
- Password
- Confirm Password
- Age
- Terms and Conditions checkbox
- Submit button

**Validation rules:**

- All fields are required.
- Full Name must contain at least three characters.
- Email must use a valid email format.
- Password must contain at least six characters.
- Confirm Password must match Password.
- Age must be 18 or above.
- Terms and Conditions must be checked.

If validation succeeds, the page displays:

```text
Registration successful!
```

**JavaScript concepts:** Form validation, regular expressions, conditional statements, event handling, DOM manipulation, and input value handling.

### Q4: Local Storage - Registered Users

This question extends the registration form by storing successfully registered users in browser Local Storage.

- Stores user information under the `users` key
- Stores name, email, and age as JSON data
- Prevents duplicate registrations
- Displays registered users in a table
- Clears all saved users with the **Clear All Users** button
- Does not store passwords in the user list

**Registered users table:**

| S.N. | Name | Email | Age |
| ---: | --- | --- | ---: |
| 1 | Example User | example@gmail.com | 20 |

**JavaScript concepts:** Objects, arrays, `localStorage.setItem()`, `localStorage.getItem()`, `localStorage.removeItem()`, `JSON.stringify()`, `JSON.parse()`, dynamic table creation, and DOM manipulation.

> **Privacy note:** Browser Local Storage is intended for non-sensitive application data. Do not store passwords or other sensitive information in it.

## How to Run

1. Clone the repository:

   ```bash
   git clone https://github.com/sailendravai/WAD_LAB_3.git
   ```

2. Open the project directory:

   ```bash
   cd WAD_LAB_3
   ```

3. Open `index.html` in any modern web browser.

4. Test all four exercises by entering values and interacting with the buttons.

For automatic browser refresh during development, open the project with the Visual Studio Code **Live Server** extension.

## Learning Outcomes

After completing this assignment, you will have practiced:

- Basic JavaScript programming
- Arithmetic operations
- HTML element manipulation through the DOM
- Dynamic text and CSS style updates
- User event and button handling
- Input validation and regular expressions
- JavaScript objects and arrays
- JSON serialization and parsing
- Browser Local Storage
- Dynamic HTML table creation

## Conclusion

This project demonstrates how HTML, CSS, and JavaScript can be combined in a single file to create interactive web interfaces. The exercises provide practical experience with arithmetic operations, DOM manipulation, form validation, event handling, and browser storage.
