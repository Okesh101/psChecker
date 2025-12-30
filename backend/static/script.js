const BACKEND_API = "https://pschecker.up.railway.app/Check_Password";
// const BACKEND_API_LOCAL = "http://127.0.0.1:5000/Check_Password"

const passwordInput = document.getElementById('password');
    const eyeIcon = document.getElementById('eye-icon');

    // Add an event listener to the eye icon for the click event
    eyeIcon.addEventListener('click', function() {
        // Toggle the type of the input between "password" and "text"
        if (passwordInput.type === 'password') {
            passwordInput.type = 'text'; // Show the password
            eyeIcon.textContent = '🙈';  // Change the icon to indicate visibility
        } else {
            passwordInput.type = 'password'; // Hide the password
            eyeIcon.textContent = '👁️';  // Change the icon to indicate hidden
        }
    });

function scrollToChecker() {
    document.getElementById('checker').scrollIntoView({ behavior: 'smooth' });
}

function checkAgain() {
    document.getElementById("result").value = "";
    document.getElementById("password").value = "";
}


async function checkPassword() {
    document.getElementById("result").value = "";
    const resultDiv = document.getElementById("result");
    const password = document.getElementById("password").value;
    if (!password) {
        alert("Please enter a password!");
        return;
    }

    try {
        const response = await fetch(BACKEND_API, {
            method: "POST",
            headers: { "Content-Type": "application/json" },
            body: JSON.stringify({ password: password })
        });
    
        if (!response.ok) {
            const errorData = await response.json();
            throw new Error(errorData.error || `HTTP error! Status: ${response.status}`);
        }
        const result = await response.json();
        resultDiv.value = result.message;
    }
    catch (error) {
        console.error("Error checking password: ", error);
        resultDiv.value = `Failed to connect to the server or check password: ${error.message}`;
    }
}
