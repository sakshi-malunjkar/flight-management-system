// Load and display passengers
async function loadPassengers() {
    try {
        const response = await fetch(`${API_BASE}/api/passengers`);
        const passengers = await response.json();
        displayPassengers(passengers);
    } catch (error) {
        console.error('Error loading passengers:', error);
        document.getElementById('passengers-container').innerHTML = 
            '<div class="error">Error loading passengers</div>';
    }
}

function displayPassengers(passengers) {
    const container = document.getElementById('passengers-container');
    
    if (passengers.length === 0) {
        container.innerHTML = '<div class="loading">No passengers found</div>';
        return;
    }

    let html = '<div class="passengers-grid">';
    passengers.forEach(passenger => {
        html += `
            <div class="passenger-card">
                <h4>${passenger.name} (ID: ${passenger.passengerId})</h4>
                <p><strong>Flight:</strong> ${passenger.flightNumber}</p>
                <p><strong>Seats:</strong> ${passenger.bookedSeats}</p>
                <p><strong>Contact:</strong> ${passenger.contact}</p>
                <p><strong>Age:</strong> ${passenger.age}</p>
            </div>
        `;
    });
    html += '</div>';
    container.innerHTML = html;
}

// Cancel booking function
async function cancelBooking() {
    const passengerId = document.getElementById('cancelPassengerId').value;
    
    if (!passengerId) {
        alert('Please enter a Passenger ID');
        return;
    }

    const resultDiv = document.getElementById('cancel-result');
    resultDiv.innerHTML = '<div class="loading">Cancelling booking...</div>';

    try {
        const response = await fetch(`${API_BASE}/api/cancel`, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify({ passengerId: passengerId })
        });

        const result = await response.json();
        displayCancelResult(result);
        
        // Refresh all data
        loadFlights();
        loadStats();
        loadPassengers();
        loadWaitingList();
        
    } catch (error) {
        console.error('Error cancelling booking:', error);
        resultDiv.innerHTML = `
            <div class="error">
                Cancellation failed: ${error.message}
            </div>
        `;
    }
}

function displayCancelResult(result) {
    const resultDiv = document.getElementById('cancel-result');
    
    if (result.status === 'success') {
        resultDiv.innerHTML = `
            <div class="success">
                ✅ Booking cancelled successfully!<br>
                <strong>Freed seats:</strong> ${result.freedSeats}<br>
                <strong>Flight:</strong> ${result.flightNumber}<br>
                <em>Waiting list has been processed automatically</em>
            </div>
        `;
        document.getElementById('cancelPassengerId').value = '';
    } else {
        resultDiv.innerHTML = `
            <div class="error">
                ❌ ${result.message}
            </div>
        `;
    }
}

// Load waiting list
async function loadWaitingList() {
    try {
        const response = await fetch(`${API_BASE}/api/waiting`);
        const waitingData = await response.json();
        displayWaitingList(waitingData);
    } catch (error) {
        console.error('Error loading waiting list:', error);
        document.getElementById('waiting-container').innerHTML = 
            '<div class="error">Error loading waiting list</div>';
    }
}

function displayWaitingList(waitingData) {
    const container = document.getElementById('waiting-container');
    
    if (waitingData.length === 0) {
        container.innerHTML = '<div class="loading">No waiting list data</div>';
        return;
    }

    const data = waitingData[0]; // First object contains our data
    container.innerHTML = `
        <div class="waiting-card">
            <h3>Waiting List Status</h3>
            <p><strong>Total Waiting:</strong> ${data.totalWaiting} passengers</p>
            <p>${data.message}</p>
            <p><em>When seats become available, waiting passengers are automatically booked!</em></p>
        </div>
    `;
}