let gateway = `ws://${window.location.hostname}/ws`;
let websocket;
let rgbChart = null;
let chartData = {
    r: [],
    g: [],
    b: []
};

window.addEventListener('load', onLoad);

function onLoad() {
    websocket = new WebSocket(gateway);

    websocket.onopen = function(event) {
        document.getElementById("status").innerHTML = "Connected";
        document.getElementById("status").style.color = "green";
    };

    websocket.onmessage = function(event) {
        let data = JSON.parse(event.data);

        // Update color display
        document.getElementById("colorName").innerHTML = data.color;
        updateColorBox(data.color);

        // Update raw RGB
        document.getElementById("rawRGB").innerHTML = 
            "R: " + Math.round(data.r) + 
            " G: " + Math.round(data.g) + 
            " B: " + Math.round(data.b);

        // Update normalized RGB
        document.getElementById("normRGB").innerHTML = 
            "R: " + data.rNorm.toFixed(1) + "% " +
            "G: " + data.gNorm.toFixed(1) + "% " +
            "B: " + data.bNorm.toFixed(1) + "%";

        // Update chart
        updateChart(data.r, data.g, data.b);
    };

    websocket.onerror = function(event) {
        document.getElementById("status").innerHTML = "Connection Error";
        document.getElementById("status").style.color = "red";
    };

    websocket.onclose = function(event) {
        document.getElementById("status").innerHTML = "Disconnected";
        document.getElementById("status").style.color = "orange";
        // Try to reconnect after 3 seconds
        setTimeout(onLoad, 3000);
    };

    // Initialize chart
    initChart();
}

function startSystem() {
    if(websocket && websocket.readyState === WebSocket.OPEN) {
        websocket.send("START");
        console.log("System started");
    }
}

function stopSystem() {
    if(websocket && websocket.readyState === WebSocket.OPEN) {
        websocket.send("STOP");
        console.log("System stopped");
    }
}

function calibrateWhite() {
    if(websocket && websocket.readyState === WebSocket.OPEN) {
        websocket.send("CALIBRATE_WHITE");
        document.getElementById("calibrationStatus").innerHTML = "Calibrating white...";
        setTimeout(() => {
            document.getElementById("calibrationStatus").innerHTML = "White calibration completed!";
        }, 2000);
    }
}

function calibrateBlack() {
    if(websocket && websocket.readyState === WebSocket.OPEN) {
        websocket.send("CALIBRATE_BLACK");
        document.getElementById("calibrationStatus").innerHTML = "Calibrating black...";
        setTimeout(() => {
            document.getElementById("calibrationStatus").innerHTML = "Black calibration completed!";
        }, 2000);
    }
}

function updateColorBox(color) {
    let colorBox = document.getElementById("colorBox");
    let colorMap = {
        "RED": "#FF0000",
        "GREEN": "#00FF00",
        "BLUE": "#0000FF",
        "UNKNOWN": "#808080"
    };
    colorBox.style.backgroundColor = colorMap[color] || "#808080";
}

function initChart() {
    let ctx = document.getElementById("rgbChart").getContext("2d");
    rgbChart = new Chart(ctx, {
        type: "line",
        data: {
            labels: [],
            datasets: [
                {
                    label: "Red",
                    borderColor: "rgb(255, 99, 132)",
                    backgroundColor: "rgba(255, 99, 132, 0.1)",
                    data: []
                },
                {
                    label: "Green",
                    borderColor: "rgb(75, 192, 75)",
                    backgroundColor: "rgba(75, 192, 75, 0.1)",
                    data: []
                },
                {
                    label: "Blue",
                    borderColor: "rgb(54, 162, 235)",
                    backgroundColor: "rgba(54, 162, 235, 0.1)",
                    data: []
                }
            ]
        },
        options: {
            responsive: true,
            scales: {
                y: {
                    beginAtZero: true,
                    max: 100
                }
            },
            plugins: {
                legend: {
                    display: true,
                    position: "top"
                }
            }
        }
    });
}

function updateChart(r, g, b) {
    if(!rgbChart) return;

    let labels = rgbChart.data.labels;
    let dataR = rgbChart.data.datasets[0].data;
    let dataG = rgbChart.data.datasets[1].data;
    let dataB = rgbChart.data.datasets[2].data;

    // Keep only last 20 data points
    if(labels.length >= 20) {
        labels.shift();
        dataR.shift();
        dataG.shift();
        dataB.shift();
    }

    labels.push(labels.length);
    dataR.push(r);
    dataG.push(g);
    dataB.push(b);

    rgbChart.update();
}
