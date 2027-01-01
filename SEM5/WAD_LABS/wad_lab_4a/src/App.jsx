
import React, { useState } from 'react';

function App() {

  const [num1, setNum1] = useState("");
  const [num2, setNum2] = useState("");
  const [result, setResult] = useState("");
  const [error, setError] = useState(false);

  // Function to perform calculation
  function calculate(operation) {

    // Check if any input is empty
    if (num1 === "" || num2 === "") {
      setError(true);
      setResult("");
      return;
    }

    // Validate numbers using regex
    const pattern = /^-?\d+(\.\d+)?$/;

    if (!pattern.test(num1) || !pattern.test(num2)) {
      setError(true);
      setResult("");
      return;
    }

    setError(false);

    // Convert input values into numbers
    let a = Number(num1);
    let b = Number(num2);

    if (operation === "add") {
      setResult(a + b);
    }
    else if (operation === "subtract") {
      setResult(a - b);
    }
    else if (operation === "multiply") {
      setResult(a * b);
    }
  }

  return (
    <div>

      <h2>Simple Calculator</h2>

      <label>Number 1:</label>
      <input
        type="text"
        value={num1}
        onChange={(e) => setNum1(e.target.value)}
      />

      <br /><br />

      <label>Number 2:</label>
      <input
        type="text"
        value={num2}
        onChange={(e) => setNum2(e.target.value)}
      />

      <br /><br />

      <button onClick={() => calculate("add")}>
        Addition
      </button>

      <button onClick={() => calculate("subtract")}>
        Subtraction
      </button>

      <button onClick={() => calculate("multiply")}>
        Multiplication
      </button>

      <p id="result" style={{ fontWeight: "bold" }}>
        Result: {result}
      </p>

      <p className="error" style={{ display: error ? "block" : "none" }}>
        Please enter both numbers
      </p>

      <style>
  {`
    .error {
      color: red;
      display: none;
    }

    button {
      margin-right: 10px;
      padding: 8px 15px;
      cursor: pointer;
    }

    input {
      padding: 5px;
      margin-left: 5px;
    }

    h2 {
      color: blue;
    }
  `}
</style>

    </div>
  );
}

export default App;
