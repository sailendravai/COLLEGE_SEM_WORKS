
import React, { useState } from 'react';

function App() {

  // State variables
  const [name, setName] = useState("");
  const [email, setEmail] = useState("");
  const [password, setPassword] = useState("");
  const [confirmPassword, setConfirmPassword] = useState("");
  const [age, setAge] = useState("");
  const [agree, setAgree] = useState(false);

  const [errors, setErrors] = useState([]);

  // Form submission function
  const handleSubmit = (e) => {
    e.preventDefault();

    let newErrors = [];

    // Name validation
    if (name === "") {
      newErrors.push("Full Name is required");
    } else if (name.length < 3) {
      newErrors.push("Name must be at least 3 characters");
    }

    // Email validation
    if (email === "") {
      newErrors.push("Email is required");
    } else if (!/^[^\s@]+@[^\s@]+\.[^\s@]+$/.test(email)) {
      newErrors.push("Please enter a valid email");
    }

    // Password validation
    if (password === "") {
      newErrors.push("Password is required");
    } else if (password.length < 6) {
      newErrors.push("Password must be at least 6 characters");
    }

    // Confirm Password validation
    if (confirmPassword === "") {
      newErrors.push("Confirm Password is required");
    } else if (confirmPassword !== password) {
      newErrors.push("Passwords do not match");
    }

    // Age validation
    if (age === "") {
      newErrors.push("Age is required");
    } else if (Number(age) < 18) {
      newErrors.push("Age must be 18 or above");
    }

    // Checkbox validation
    if (!agree) {
      newErrors.push("Please agree to terms and conditions");
    }

    setErrors(newErrors);

    if (newErrors.length === 0) {
      alert("Registration successful!");
    }
  };

  return (
    <div style={{ textAlign: "left" }}>

      <h2>Registration Form</h2>

      <form onSubmit={handleSubmit}>

        <label>Full Name:</label>
        <br />
        <input
          type="text"
          value={name}
          onChange={(e) => setName(e.target.value)}
        />
        <br /><br />

        <label>Email:</label>
        <br />
        <input
          type="text"
          value={email}
          onChange={(e) => setEmail(e.target.value)}
        />
        <br /><br />

        <label>Password:</label>
        <br />
        <input
          type="password"
          value={password}
          onChange={(e) => setPassword(e.target.value)}
        />
        <br /><br />

        <label>Confirm Password:</label>
        <br />
        <input
          type="password"
          value={confirmPassword}
          onChange={(e) => setConfirmPassword(e.target.value)}
        />
        <br /><br />

        <label>Age:</label>
        <br />
        <input
          type="number"
          value={age}
          onChange={(e) => setAge(e.target.value)}
        />
        <br /><br />

        <label>
          <input
            type="checkbox"
            checked={agree}
            onChange={(e) => setAgree(e.target.checked)}
          />
          I agree to terms & conditions
        </label>

        <br /><br />

        <button type="submit">Register</button>

      </form>

      {errors.length > 0 && (
        <div>
          <h3>Please fix the following errors:</h3>

          <ul>
            {errors.map((error, index) => (
              <li key={index}>{error}</li>
            ))}
          </ul>
        </div>
      )}

    </div>
  );
}

export default App;
