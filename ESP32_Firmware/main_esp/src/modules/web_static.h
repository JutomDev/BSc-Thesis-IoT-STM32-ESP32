#pragma once
#include <Arduino.h>

const char index_css[] PROGMEM = R"rawliteral(
:root { 
    --bg: #121212; 
    --card: #1e1e1e; 
    --text: #e0e0e0; 
    --accent: #00bcd4; 
    --danger: #ff5252; 
    --success: #00e676; 
}
* { box-sizing: border-box; }
body { 
    font-family: 'Segoe UI', Roboto, Helvetica, Arial, sans-serif; 
    background: var(--bg); 
    color: var(--text); 
    margin: 0; 
    padding: 20px; 
    display: flex; 
    flex-direction: column; 
    align-items: center; 
}

h1 { 
    color: var(--text);
    text-align: center;
    border-bottom: 2px solid var(--accent); 
    padding-bottom: 10px; 
    margin-bottom: 30px; 
    text-transform: uppercase;
    letter-spacing: 1px;
}

h2 { 
    color: var(--accent); 
    font-size: 1.1rem; 
    border-bottom: 1px solid #333; 
    padding-bottom: 10px; 
    margin-top: 0; 
}

/* Główny układ - Siatka */
.dashboard { 
    display: grid; 
    grid-template-columns: repeat(auto-fit, minmax(450px, 1fr)); 
    gap: 20px; 
    width: 100%; 
    max-width: 1200px; 
}

.card { 
    background: var(--card); 
    border-radius: 12px; 
    padding: 20px; 
    box-shadow: 0 4px 10px rgba(0,0,0,0.5); 
    display: flex;
    flex-direction: column;
}

/* Wideo */
.video-container { 
    width: 100%; 
    height: 100%;
    min-height: 250px;
    background: #000; 
    border-radius: 8px; 
    border: 1px solid #333; 
    overflow: hidden; 
    display: flex;
    align-items: center;
    justify-content: center;
}
img#stream { 
    width: 100%; 
    height: 100%; 
    object-fit: contain; 
}

/* --- POPRAWKA WYRÓWNANIA --- */
/* Zmiana z flex na grid dla idealnego wyrównania kolumn */
.data-row { 
    display: grid;
    /* Kolumna 1: Etykieta (reszta miejsca) | Kolumna 2: Wartość (dopasowana) | Kolumna 3: Jednostka (sztywna szerokość) */
    grid-template-columns: 1fr auto 40px; 
    align-items: center;
    margin-bottom: 12px; 
    padding-bottom: 5px; 
    border-bottom: 1px solid #2a2a2a; 
    font-size: 0.95rem;
}
.data-row:last-child { border-bottom: none; }

.value { 
    font-weight: bold; 
    color: var(--accent); 
    font-family: 'Courier New', monospace;
    font-size: 1.1rem;
    text-align: right; /* Liczby do prawej w swojej kolumnie */
}

/* Styl dla jednostek (trzecia kolumna grida) */
.unit {
    color: #888;
    margin-left: 5px;
    font-size: 0.9rem;
}

/* Sekcja Sterowania */
.control-card { grid-column: 1 / -1; }

.btn-stop { 
    background: var(--danger); 
    color: white; 
    width: 100%; 
    font-size: 1.2rem; 
    font-weight: bold;
    padding: 15px; 
    border: none;
    border-radius: 8px;
    margin-bottom: 20px; 
    cursor: pointer;
    text-transform: uppercase;
    box-shadow: 0 0 15px rgba(255, 124, 124, 0.4);
}
.btn-stop:hover { background: #ff3a4b; }

.control-grid { 
    display: grid; 
    grid-template-columns: repeat(auto-fit, minmax(300px, 1fr)); 
    gap: 15px; 
}

.control-group { 
    display: flex; 
    align-items: center; 
    background: #252525; 
    padding: 10px 15px; 
    border-radius: 8px; 
    gap: 10px;
}
.control-label { flex: 1; font-weight: 500; font-size: 0.9rem; }

input[type="number"] { 
    width: 80px; 
    padding: 8px; 
    border-radius: 4px; 
    border: 1px solid #444; 
    background: #333; 
    color: var(--accent); 
    text-align: center; 
    font-weight: bold; 
}
button.cmd-btn { 
    padding: 8px 20px; 
    background: var(--accent); 
    border: none; 
    border-radius: 4px; 
    color: #000; 
    font-weight: bold; 
    cursor: pointer; 
    transition: 0.2s; 
}
button.cmd-btn:hover { filter: brightness(1.2); }

.action-buttons { display: flex; gap: 10px; justify-content: flex-end; }
.btn-home { background: #ff9800 !important; color: #fff !important; }
.btn-clear { background: #607d8b !important; color: #fff !important; }

@media (max-width: 768px) {
    .dashboard { grid-template-columns: 1fr; }
    .control-grid { grid-template-columns: 1fr; }
}
)rawliteral";

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="pl">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Panel Sterowania ESP32</title>
    <link rel="stylesheet" href="/style.css">
</head>
<body>
    <h1>Panel Sterowania</h1>
    
    <div class="dashboard">
        
        <section class="card">
            <h2>Podgląd Wideo (OV3660)</h2>
            <div class="video-container">
                <img id="stream" src="" alt="Oczekiwanie na strumień...">
            </div>
        </section>

        <section class="card">
            <h2>Sensory</h2>
            <div class="data-row"><span>Potencjometr:</span> <span class="value" id="val_pot">--</span> <span class="unit">%</span></div>
            <div class="data-row"><span>Fotorezystor:</span> <span class="value" id="val_photo">--</span> <span class="unit"></span></div>
            <div class="data-row"><span>Temp. PCB:</span> <span class="value" id="val_temp">--</span> <span class="unit">&deg;C</span></div>
            <div class="data-row"><span>Temp. DS18B20:</span> <span class="value" id="val_ds">--</span> <span class="unit">&deg;C</span></div>
            <div class="data-row"><span>Napięcie Zasilania:</span> <span class="value" id="val_volt">--</span> <span class="unit">V</span></div>
        </section>

        <section class="card">
            <h2>IMU (Pozycja)</h2>
            <div class="data-row"><span>Pitch (Pochylenie):</span> <span class="value" id="val_pitch">--</span> <span class="unit">&deg;</span></div>
            <div class="data-row"><span>Roll (Przechył):</span> <span class="value" id="val_roll">--</span> <span class="unit">&deg;</span></div>
            <div class="data-row"><span>Yaw (Obrót):</span> <span class="value" id="val_yaw">--</span> <span class="unit">&deg;</span></div>
        </section>

        <section class="card">
            <h2>Status Systemu</h2>
            <div class="data-row"><span>Uptime:</span> <span class="value" id="val_uptime">--</span> <span class="unit">s</span></div>
            <div class="data-row"><span>Enkoder:</span> <span class="value" id="val_enc">--</span> <span class="unit"></span></div>
            <div class="data-row"><span>Kąt Silnika (ABS):</span> <span class="value" id="val_pos">--</span> <span class="unit">&deg;</span></div>
            <div class="data-row"><span>Ostatni Klawisz:</span> <span class="value" id="val_key">[-]</span> <span class="unit"></span></div>
            <div class="data-row"><span>Stan Silnika:</span> <span class="value" id="val_run">--</span> <span class="unit"></span></div>
            <div class="data-row"><span>Rejestr Błędów:</span> <span class="value" style="color:var(--danger)" id="val_err">0x0</span> <span class="unit"></span></div>
        </section>

        <section class="card control-card">
            <h2>Panel Sterowania Silnikiem</h2>
            
            <button class="btn-stop" onclick="sendCmd(2, 0)">STOP AWARYJNY</button> 
            
            <div class="control-grid">
                
                <div class="control-group">
                    <span class="control-label">Jazda Ciągła (kroki/s):</span>
                    <input type="number" id="in_speed" value="100" min="0" max="2000" step="10">
                    <button class="cmd-btn" onclick="sendCmdFromInput(1, 'in_speed')">START</button> 
                </div>

                <div class="control-group">
                    <span class="control-label">Przesuń o Kąt (+/- &deg;):</span>
                    <input type="number" id="in_move_deg" value="15.0" step="0.5">
                    <button class="cmd-btn" onclick="sendCmdFromInput(4, 'in_move_deg')">RUCH</button> 
                </div>

                <div class="control-group">
                    <span class="control-label">Idź do Kąta (0-360&deg;):</span>
                    <input type="number" id="in_pos_deg" value="0.0" min="0" max="360" step="0.5">
                    <button class="cmd-btn" onclick="sendCmdFromInput(5, 'in_pos_deg')">IDŹ</button> 
                </div>

                <div class="control-group">
                    <span class="control-label">Buzzer (ms):</span>
                    <input type="number" id="in_beep" value="100" step="50">
                    <button class="cmd-btn" onclick="sendCmdFromInput(3, 'in_beep')">BEEP</button> 
                </div>
                
            </div>
        </section>
    </div>

    <script>
        window.onload = function() {
            document.getElementById("stream").src = "http://" + window.location.hostname + ":81/stream";
            setInterval(fetchData, 200);
        }

        function fetchData() {
            fetch('/data').then(r => r.json()).then(d => {
                ['uptime','pot','photo','enc','pitch','roll','yaw'].forEach(k => {
                    let el = document.getElementById('val_'+k);
                    if(el) el.innerText = d[k];
                });

                document.getElementById('val_temp').innerText = d.temp_pcb;
                document.getElementById('val_ds').innerText = d.temp_ds;
                document.getElementById('val_key').innerText = "[" + d.key + "]";
                document.getElementById('val_volt').innerText = d.volt;
                document.getElementById('val_pos').innerText = d.pos; 
                
                let runEl = document.getElementById('val_run');
                runEl.innerText = (d.m_run) ? "JAZDA" : "STOP";
                runEl.style.color = (d.m_run) ? "var(--success)" : "var(--accent)";

                document.getElementById('val_err').innerText = "0x" + Number(d.err).toString(16).toUpperCase();
            }).catch(e => console.log("Błąd połączenia", e));
        }

        function sendCmd(id, val) {
            fetch('/send?id=' + id + '&val=' + val)
                .then(response => { if (response.ok) console.log("OK"); });
        }

        function sendCmdFromInput(id, inputId) {
            let rawVal = document.getElementById(inputId).value;
            let valToSend = rawVal;
            if (id == 4 || id == 5) valToSend = Math.round(parseFloat(rawVal) * 100);
            sendCmd(id, valToSend);
        }
    </script>
</body>
</html>
)rawliteral";