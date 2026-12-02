#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

//Configuracion para pantalla
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3c 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Credenciales de tu red WiFi
const char* ssid = "";
const char* password = "";

// Configuración de IP fija asignada
IPAddress local_IP(192, 168, 1, 200);
IPAddress gateway(192, 168, 1, 254);
IPAddress subnet(255, 255, 255, 0);
IPAddress primaryDNS(192, 168, 1, 254);
IPAddress secondaryDNS(8, 8, 8, 8);

WebServer server(80);

const char* filename = "/incidentes.csv";

// Interfaz Web HTML alojada en el ESP32
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
  <meta charset='UTF-8'>
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Registro de Incidentes</title>
  <style>
    body {
      font-family: Calibri, Candara, Segoe, "Segoe UI", Optima, Arial, sans-serif;
      background-color: #f4f7f6;
      margin: 0;
      padding: 20px;
    }

    .container {
      max-width: 650px;
      background: white;
      padding: 30px;
      border-radius: 10px; 
      box-shadow: 0px 4px 10px rgba(0,0,0,0.1);
      margin: auto;
    }

    h2 {
      color: #000000;
      text-align: center;
    }

    label {
      font-weight: regular;
      display: block;
      margin-top: 10px;
      color: #000000;
      font-size: 18px;
      text-align: center;
    }

    /* Estilo base para campos de texto, fechas y observaciones */
    input[type="text"], input[type="datetime-local"], select, textarea {
      width: 100%;
      box-sizing: border-box;
      margin-top: 5px;
      font-size: 14px;
      border-radius: 6px;
      line-height: 1.5;
      padding: 5px 10px;
      transition: box-shadow 100ms ease-in, border 100ms ease-in, background-color 100ms ease-in;
      border: 2px solid #dee1e2;
      color: rgb(14, 14, 16);
      background: #dee1e2;
      display: block;
      outline: none;
      text-align: center;
      font-family: Calibri, Candara, Segoe, "Segoe UI", Optima, Arial, sans-serif;
    }

    input[type="text"], input[type="datetime-local"], select {
      height: 36px;
    }

    input[type="text"]:hover, input[type="datetime-local"]:hover, select:hover, textarea:hover {
      border-color: #ccc;
    }

    input[type="text"]:focus, input[type="datetime-local"]:focus, select:focus, textarea:focus {
      border-color: #000000;
      background: #ebebeb;
    }

    .checkbox-group {
      display: flex;
      flex-wrap: wrap;
      gap: 8px;
      margin-top: 8px;
      justify-content: center;
    }

    .checkbox-group input[type="checkbox"] {
      display: none;
    }

    /* --- ESTILOS DE BOTONES EXTRAÍDOS DE PRUEBAS_2 --- */

    /* Keyframes de animación reutilizados por Ejemplo1 y Ejemplo2 */
    @-webkit-keyframes move-up-alternate {
      0% { transform: translateY(0); }
      50% { transform: translateY(80%); }
      51% { transform: translateY(-80%); }
      to { transform: translateY(0); }
    }

    @keyframes move-up-alternate {
      0% { transform: translateY(0); }
      50% { transform: translateY(80%); }
      51% { transform: translateY(-80%); }
      to { transform: translateY(0); }
    }

    /* EJEMPLO 1 (.btn-31) -> Guardar, Descargar CSV, Borrar todo */
    .btn-31, .btn-31 *, .btn-31 :after, .btn-31 :before, .btn-31:after, .btn-31:before {
      border: 0 solid;
      box-sizing: border-box;
    }

    .btn-31 {
      -webkit-tap-highlight-color: transparent;
      -webkit-appearance: button;
      background-color: #dee1e2;
      background-image: none;
      color: #fff;
      cursor: pointer;
      font-family: Calibri, Candara, Segoe, "Segoe UI", Optima, Arial, sans-serif !important;
      font-size: 100%;
      font-weight: 900;
      line-height: 1.5;
      margin: 15px 0 0 0;
      -webkit-mask-image: -webkit-radial-gradient(#000, #fff);
      padding: 1rem 2rem;
      position: relative;
      text-transform: none;
      display: block;
      width: 100%;
      text-decoration: none;
      text-align: center;
    }

    .btn-31:disabled { cursor: default; }
    .btn-31:-moz-focusring { outline: auto; }
    .btn-31 svg { display: block; vertical-align: middle; }
    .btn-31 [hidden] { display: none; }

    .btn-31:before {
      --progress: 100%;
      background: #000;
      -webkit-clip-path: polygon(100% 0, var(--progress) var(--progress), 0 100%, 100% 100%);
      clip-path: polygon(100% 0, var(--progress) var(--progress), 0 100%, 100% 100%);
      content: "";
      inset: 0;
      position: absolute;
      transition: -webkit-clip-path 0.2s ease, clip-path 0.2s ease;
    }

    .btn-31:hover:before { --progress: 0%; }
    .btn-31 .text-container { display: block; overflow: hidden; position: relative; }
    .btn-31 .text { display: block; font-weight: 900; mix-blend-mode: difference; position: relative; }
    .btn-31:hover .text {
      -webkit-animation: move-up-alternate 0.3s ease forwards;
      animation: move-up-alternate 0.3s ease forwards;
    }

    /* EJEMPLO 2 (.btn-17) -> Equipos Afectados */
    .btn-17, .btn-17 *, .btn-17 :after, .btn-17 :before, .btn-17:after, .btn-17:before {
      border: 0 solid;
      box-sizing: border-box;
    }

    .btn-17 {
      -webkit-tap-highlight-color: transparent;
      -webkit-appearance: button;
      background-color: #dee1e2;
      background-image: none;
      color: #fff;
      cursor: pointer;
      font-family: Calibri, Candara, Segoe, "Segoe UI", Optima, Arial, sans-serif !important;
      font-size: 100%;
      font-weight: 900;
      line-height: 1.5;
      margin: 0;
      -webkit-mask-image: -webkit-radial-gradient(#000, #fff);
      padding: 0.8rem 2rem;
      text-transform: none;
      border-radius: 99rem;
      z-index: 0;
      display: inline-block;
      user-select: none;
    }

    .btn-17:disabled { cursor: default; }
    .btn-17:-moz-focusring { outline: auto; }
    .btn-17 svg { display: block; vertical-align: middle; }
    .btn-17 [hidden] { display: none; }

    .btn-17, .btn-17 .text-container {
      overflow: hidden;
      position: relative;
    }

    .btn-17 .text-container { display: block; mix-blend-mode: difference; }
    .btn-17 .text { display: block; position: relative; }
    .btn-17:hover .text {
      -webkit-animation: move-up-alternate 0.3s forwards;
      animation: move-up-alternate 0.3s forwards;
    }

    .btn-17:after, .btn-17:before {
      --skew: 0.2;
      background: #000;
      content: "";
      display: block;
      height: 102%;
      left: calc(-50% - 50% * var(--skew));
      pointer-events: none;
      position: absolute;
      top: -104%;
      transform: skew(calc(150deg * var(--skew))) translateY(var(--progress, 0));
      transition: transform 0.2s ease;
      width: 100%;
    }

    .btn-17:after {
      --progress: 0%;
      left: calc(50% + 50% * var(--skew));
      top: 102%;
      z-index: -1;
    }

    .btn-17:hover:before, .btn-17:has(input:checked):before { --progress: 100%; }
    .btn-17:hover:after, .btn-17:has(input:checked):after { --progress: -102%; }

    /* EJEMPLO 3 (.btn-12) -> Sistemas Afectados */
    .btn-12, .btn-12 *, .btn-12 :after, .btn-12 :before, .btn-12:after, .btn-12:before {
      border: 0 solid;
      box-sizing: border-box;
    }

    .btn-12 {
      -webkit-tap-highlight-color: transparent;
      -webkit-appearance: button;
      background-color: #dee1e2;
      background-image: none;
      color: #fff;
      cursor: pointer;
      font-family: Calibri, Candara, Segoe, "Segoe UI", Optima, Arial, sans-serif !important;
      font-size: 100%;
      font-weight: 900;
      line-height: 1.5;
      margin: 0;
      -webkit-mask-image: -webkit-radial-gradient(#000, #fff);
      padding: 0.8rem 2rem;
      text-transform: none;
      border-radius: 99rem;
      overflow: hidden;
      position: relative;
      display: inline-block;
      user-select: none;
    }

    .btn-12:disabled { cursor: default; }
    .btn-12:-moz-focusring { outline: auto; }
    .btn-12 svg { display: block; vertical-align: middle; }
    .btn-12 [hidden] { display: none; }

    .btn-12 .text-container { display: block; overflow: hidden; position: relative; }
    .btn-12 .text { display: block; font-weight: 900; mix-blend-mode: difference; position: relative; }

    .btn-12:after, .btn-12:before {
      background: linear-gradient(90deg, #000 25%, transparent 0, transparent 50%, #000 0, #000 75%, transparent 0);
      content: "";
      inset: 0;
      position: absolute;
      transform: translateY(var(--progress, 100%));
      transition: transform 0.2s ease;
    }

    .btn-12:after {
      --progress: -100%;
      background: linear-gradient(90deg, transparent 0, transparent 25%, #000 0, #000 50%, transparent 0, transparent 75%, #000 0);
      z-index: -1;
    }

    .btn-12:hover:after, .btn-12:hover:before,
    .btn-12:has(input:checked):after, .btn-12:has(input:checked):before {
      --progress: 0;
    }

    /* EJEMPLO 4 (.btn-5) -> Bandera del SAD */
    .btn-5, .btn-5 *, .btn-5 :after, .btn-5 :before, .btn-5:after, .btn-5:before {
      border: 0 solid;
      box-sizing: border-box;
    }

    .btn-5 {
      -webkit-tap-highlight-color: transparent;
      -webkit-appearance: button;
      background-color: #dee1e2;
      background-image: none;
      color: #fff;
      cursor: pointer;
      font-family: Calibri, Candara, Segoe, "Segoe UI", Optima, Arial, sans-serif !important;
      font-size: 100%;
      font-weight: 900;
      line-height: 1.5;
      margin: 0;
      -webkit-mask-image: -webkit-radial-gradient(#000, #fff);
      padding: 0.8rem 2rem;
      text-transform: none;
      border-radius: 99rem;
      overflow: hidden;
      position: relative;
      display: inline-block;
      user-select: none;
    }

    .btn-5:disabled { cursor: default; }
    .btn-5:-moz-focusring { outline: auto; }
    .btn-5 svg { display: block; vertical-align: middle; }
    .btn-5 [hidden] { display: none; }

    .btn-5 .text-container { display: block; overflow: hidden; position: relative; }
    .btn-5 .text { display: block; font-weight: 900; mix-blend-mode: difference; position: relative; }

    .btn-5:before {
      --tilt: 1.2rem;
      background: #000;
      -webkit-clip-path: polygon(0 0, calc(100% - var(--tilt)) 0, 100% 50%, calc(100% - var(--tilt)) 100%, 0 100%);
      clip-path: polygon(0 0, calc(100% - var(--tilt)) 0, 100% 50%, calc(100% - var(--tilt)) 100%, 0 100%);
      content: "";
      display: block;
      height: 100%;
      left: calc(-100% - var(--tilt));
      position: absolute;
      top: 0;
      transform: translateX(var(--progress, 0));
      transition: transform 0.2s ease;
      width: calc(100% + var(--tilt));
    }

    .btn-5:hover:before, .btn-5:has(input:checked):before {
      --progress: 100%;
    }

    /* Tabla de registros */
    .table-container {
      margin-top: 30px;
      overflow-x: auto;
    }

    table {
      width: 100%;
      border-collapse: collapse;
      min-width: 600px;
      font-size: 13px;
    }

    th, td {
      border: 1px solid #ddd;
      padding: 8px;
      text-align: center;
    }

    th {
      background-color: #000000;
      color: white;
    }

    tr:nth-child(even) {
      background-color: #f2f2f2;
    }

    .btn-edit {
      background-color: #000000;
      color: white;
      border: none;
      padding: 6px 12px;
      border-radius: 4px;
      cursor: pointer;
      font-weight: bold; 
    }

    .btn-edit:hover { background-color: #000000; }

    .btn-delete {
      background-color: #c0392b;
      color: white;
      border: none;
      padding: 6px 12px;
      border-radius: 4px;
      cursor: pointer;
      font-weight: bold;
      margin-left: 5px;
    }

    .btn-delete:hover { background-color: #962d22; }
  </style>
</head>
<body>
  <div class="container">
    <h2>Registro de incidentes</h2>
    <form action="/guardar" method="POST" id="incidentForm">
      <label>1.- N° (ID):</label>
      <input type="text" name="num" required placeholder="Ej. 1">

      <label>2.- Fecha y hora de inicio:</label>
      <input type="datetime-local" name="f_inicio" required>

      <label>3.- Fecha y hora de fin (Opcional):</label>
      <input type="datetime-local" name="f_fin">

      <label>4.- Tipo de actividad:</label>
      <input type="text" name="tipo" placeholder="Ej. Calibración, Falla, etc.">

      <label>5.- Sistema afectado:</label>
      <div class="checkbox-group">
        <label class="btn-12">
          <input type="checkbox" name="sys_gases" value="Gases">
          <span class="text-container"><span class="text">Gases</span></span>
        </label>
        <label class="btn-12">
          <input type="checkbox" name="sys_particulas" value="Partículas">
          <span class="text-container"><span class="text">Partículas</span></span>
        </label>
        <label class="btn-12">
          <input type="checkbox" name="sys_meteorologicos" value="Meteorológicos">
          <span class="text-container"><span class="text">Meteorológicos</span></span>
        </label>
      </div>

      <label>6.- Equipos afectados:</label>
      <div class="checkbox-group">
        <label class="btn-17"><input type="checkbox" name="ea_o3" value="O3"><span class="text-container"><span class="text">O3</span></span></label>
        <label class="btn-17"><input type="checkbox" name="ea_no" value="NO"><span class="text-container"><span class="text">NO</span></span></label>
        <label class="btn-17"><input type="checkbox" name="ea_no2" value="NO2"><span class="text-container"><span class="text">NO2</span></span></label>
        <label class="btn-17"><input type="checkbox" name="ea_nox" value="NOX"><span class="text-container"><span class="text">NOX</span></span></label>
        <label class="btn-17"><input type="checkbox" name="ea_co" value="CO"><span class="text-container"><span class="text">CO</span></span></label>
        <label class="btn-17"><input type="checkbox" name="ea_so2" value="SO2"><span class="text-container"><span class="text">SO2</span></span></label>
        <label class="btn-17"><input type="checkbox" name="ea_pm10" value="PM10"><span class="text-container"><span class="text">PM10</span></span></label>
        <label class="btn-17"><input type="checkbox" name="ea_pm2_5" value="PM2_5"><span class="text-container"><span class="text">PM2_5</span></span></label>
        <label class="btn-17"><input type="checkbox" name="ea_dv" value="DV"><span class="text-container"><span class="text">DV</span></span></label>
        <label class="btn-17"><input type="checkbox" name="ea_vv" value="VV"><span class="text-container"><span class="text">VV</span></span></label>
        <label class="btn-17"><input type="checkbox" name="ea_temp" value="Temp"><span class="text-container"><span class="text">Temp</span></span></label>
        <label class="btn-17"><input type="checkbox" name="ea_hr" value="HR"><span class="text-container"><span class="text">HR</span></span></label>
        <label class="btn-17"><input type="checkbox" name="ea_pb" value="PB"><span class="text-container"><span class="text">PB</span></span></label>
        <label class="btn-17"><input type="checkbox" name="ea_rs" value="RS"><span class="text-container"><span class="text">RS</span></span></label>
        <label class="btn-17"><input type="checkbox" name="ea_precip" value="Precip"><span class="text-container"><span class="text">Precip</span></span></label>
        <label class="btn-17"><input type="checkbox" name="ea_uvb" value="UVB"><span class="text-container"><span class="text">UVB</span></span></label>
        <label class="btn-17"><input type="checkbox" name="ea_uvi" value="UVI"><span class="text-container"><span class="text">UVI</span></span></label>
      </div>

      <label>7.- Bandera del SAD:</label>
      <div class="checkbox-group">
        <label class="btn-5"><input type="checkbox" name="band_ok" value="Ok"><span class="text-container"><span class="text">Ok</span></span></span></label>
        <label class="btn-5"><input type="checkbox" name="band_samp" value="<Samp"><span class="text-container"><span class="text">&lt;Samp</span></span></label>
        <label class="btn-5"><input type="checkbox" name="band_nodata" value="NoData"><span class="text-container"><span class="text">NoData</span></span></label>
        <label class="btn-5"><input type="checkbox" name="band_zero" value="Zero"><span class="text-container"><span class="text">Zero</span></span></label>
        <label class="btn-5"><input type="checkbox" name="band_span" value="Span"><span class="text-container"><span class="text">Span</span></span></label>
        <label class="btn-5"><input type="checkbox" name="band_calib" value="Calib"><span class="text-container"><span class="text">Calib</span></span></label>
        <label class="btn-5"><input type="checkbox" name="band_invld" value="InVld"><span class="text-container"><span class="text">InVld</span></span></label>
        <label class="btn-5"><input type="checkbox" name="band_maintain" value="Maintain"><span class="text-container"><span class="text">Maintain</span></span></label>
        <label class="btn-5"><input type="checkbox" name="band_standby" value="StandBy"><span class="text-container"><span class="text">StandBy</span></span></label>
        <label class="btn-5"><input type="checkbox" name="band_calm" value="Calm"><span class="text-container"><span class="text">Calm</span></span></label>
        <label class="btn-5"><input type="checkbox" name="band_mnfld" value="Mnfld"><span class="text-container"><span class="text">Mnfld</span></span></label>
      </div>

      <label>8.- Observación:</label>
      <textarea name="observacion" placeholder="Ej. Corte de suministro eléctrico" rows="2"></textarea>

      <label>9.- Clave informe:</label>
      <input type="text" name="clave" placeholder="Ej. DCC-FR-140426">

      <label>10.- Fuentes de sustento:</label>
      <input type="text" name="sustento" value="Bitácora de acceso, informe">

      <p style="text-align: center; font-size: 16px; color: #000000;">*NOTA: Si el "N°" ya existe se actualizará el registro, si es nuevo se agregará.</p>
      
      <button type="submit" class="btn-31">
        <span class="text-container">
          <span class="text">Guardar / Actualizar incidente</span>
        </span>
      </button>
    </form>

    <a href="/descargar" class="btn-31">
      <span class="text-container">
        <span class="text">Descargar archivo .csv</span>
      </span>
    </a>
    <a href="/borrar" class="btn-31" onclick="return confirm('¿Seguro que deseas borrar todos los registros?');">
      <span class="text-container">
        <span class="text">Borrar todo el registro</span>
      </span>
    </a>

    <div class="table-container" id="tablaRegistros"></div>
  </div>

  <script>
  document.addEventListener("DOMContentLoaded", cargarRegistros);

  function cargarRegistros() {
    fetch('/descargar')
      .then(response => {
        if (!response.ok) {
          // Si el servidor responde 404 (archivo no existe aún)
          document.getElementById('tablaRegistros').innerHTML = 
            '<p style="text-align:center; color:#666; margin-top:20px;">Aún no hay registros guardados.</p>';
          return null;
        }
        return response.text();
      })
      .then(csvText => {
        if (!csvText) return;
        if (csvText.includes("Aún no hay registros")) {
          document.getElementById('tablaRegistros').innerHTML = 
            '<p style="text-align:center; color:#666; margin-top:20px;">Aún no hay registros guardados.</p>';
          return;
        }
        mostrarTabla(csvText);
      })
      .catch(err => {
        console.log("Error al cargar registros:", err);
        document.getElementById('tablaRegistros').innerHTML = 
          '<p style="text-align:center; color:#666;">No se pudieron cargar los registros.</p>';
      });
  }

  function mostrarTabla(csvText) {
    const lineas = csvText.trim().split('\n');
    if (lineas.length <= 1) {
      document.getElementById('tablaRegistros').innerHTML = 
        '<p style="text-align:center; color:#666; margin-top:20px;">Aún no hay datos registrados.</p>';
      return;
    }

    let html = '<h2>Registros guardados</h2><p style="font-size:12px; color:#555; text-align:center;">Toca "Editar" para cargar los datos al formulario.</p><table><tr>';
    
    // Limpieza de marca BOM UTF-8 y separación de encabezados
    const cabeceras = lineas[0].replace(/^\uFEFF/, '').trim().split(',');
    html += `<th>Acción</th>`;
    cabeceras.forEach(c => {
      let cleanHeader = c.replace(/^"+/, '').replace(/"+\$/, '').trim();
      html += `<th>${cleanHeader}</th>`;
    });
    html += '</tr>';

    for (let i = lineas.length - 1; i >= 1; i--) {
      let fila = lineas[i].trim();
      if (!fila) continue;

      const columnas = fila.split('","').map(col => col.replace(/^"+/, '').replace(/"+$/, '').trim());
      let jsonStr = JSON.stringify(columnas).replace(/"/g, '&quot;');

      html += '<tr>';
      html += `<td>
        <button type="button" class="btn-edit" onclick="editarRegistro(${jsonStr})">Editar</button>
        <button type="button" class="btn-delete" onclick="eliminarRegistro('${columnas[0]}')">✕</button>
      </td>`;

      columnas.forEach(col => {
        let safeCol = col.replace(/</g, "&lt;").replace(/>/g, "&gt;");
        html += `<td>${safeCol}</td>`;
      });
      html += '</tr>';
    }
    html += '</table>';
    document.getElementById('tablaRegistros').innerHTML = html;
  }

  function formatearFechaParaInput(fechaCSV) {
    if (!fechaCSV || fechaCSV === 'Por definir') return '';
    let partes = fechaCSV.split(' ');
    if (partes.length === 2) {
      let dma = partes[0].split('/');
      if (dma.length === 3) {
        return `${dma[2]}-${dma[1]}-${dma[0]}T${partes[1]}`;
      }
    }
    return fechaCSV; 
  }

  function editarRegistro(cols) {
    document.querySelector('input[name="num"]').value = cols[0] || '';
    document.querySelector('input[name="f_inicio"]').value = formatearFechaParaInput(cols[1]);
    document.querySelector('input[name="f_fin"]').value = formatearFechaParaInput(cols[2]);
    document.querySelector('input[name="tipo"]').value = cols[3] || '';

    document.querySelectorAll('input[type="checkbox"]').forEach(cb => cb.checked = false);
    marcarCheckboxes(cols[4]);
    marcarCheckboxes(cols[5]);
    marcarCheckboxes(cols[6]);

    document.querySelector('textarea[name="observacion"]').value = cols[7] || '';
    document.querySelector('input[name="clave"]').value = cols[8] || '';
    document.querySelector('input[name="sustento"]').value = cols[9] || '';

    window.scrollTo({ top: 0, behavior: 'smooth' });
  }

  function marcarCheckboxes(valoresCsv) {
    if (!valoresCsv || valoresCsv === 'Ninguno' || valoresCsv === 'Ninguna') return;
    const valores = valoresCsv.split(', ');
    const checkboxes = document.querySelectorAll('.checkbox-group input[type="checkbox"]');
    checkboxes.forEach(cb => {
      if (valores.includes(cb.value)) cb.checked = true;
    });
  }

  function eliminarRegistro(num) {
    if (confirm('¿Seguro que deseas eliminar el registro N° ' + num + '?')) {
      fetch('/borrar_fila?num=' + encodeURIComponent(num))
        .then(response => response.text())
        .then(mensaje => {
          alert(mensaje);
          cargarRegistros();
        })
        .catch(err => alert('Error al eliminar el registro'));
    }
  }
</script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send(200, "text/html", index_html);
}

void handleGuardar() {
  String num = server.arg("num");

  String f_inicio = server.arg("f_inicio");
  if (f_inicio.length() >= 16) {
    String anio = f_inicio.substring(0, 4);
    String mes = f_inicio.substring(5, 7);
    String dia = f_inicio.substring(8, 10);
    String hora = f_inicio.substring(11, 16);
    f_inicio = dia + "/" + mes + "/" + anio + " " + hora;
  }

  String f_fin = server.arg("f_fin");
  if (f_fin.length() == 0) {
    f_fin = "Por definir";
  } else if (f_fin.length() >= 16) {
    String anio = f_fin.substring(0, 4);
    String mes = f_fin.substring(5, 7);
    String dia = f_fin.substring(8, 10);
    String hora = f_fin.substring(11, 16);
    f_fin = dia + "/" + mes + "/" + anio + " " + hora;
  }

  String tipo = server.arg("tipo");

  String sistema = "";
  const char* parametros_sistema[] = { "sys_gases", "sys_particulas", "sys_meteorologicos" };
  for (const char* param : parametros_sistema) {
    if (server.hasArg(param)) {
      if (sistema.length() > 0) sistema += ", ";
      sistema += server.arg(param);
    }
  }

  String equipos = "";
  const char* parametros_equipos[] = {
    "ea_o3", "ea_no", "ea_no2", "ea_nox", "ea_co", "ea_so2", "ea_pm10", "ea_pm2_5",
    "ea_dv", "ea_vv", "ea_temp", "ea_hr", "ea_pb", "ea_rs", "ea_precip", "ea_uvb", "ea_uvi"
  };
  for (const char* param : parametros_equipos) {
    if (server.hasArg(param)) {
      if (equipos.length() > 0) equipos += ", ";
      equipos += server.arg(param);
    }
  }

  String bandera = "";
  const char* parametros_bandera[] = {
    "band_ok", "band_samp", "band_nodata", "band_zero", "band_span", "band_calib",
    "band_invld", "band_maintain", "band_standby", "band_calm", "band_mnfld"
  };
  for (const char* param : parametros_bandera) {
    if (server.hasArg(param)) {
      if (bandera.length() > 0) bandera += ", ";
      bandera += server.arg(param);
    }
  }

  String observacion = server.arg("observacion");
  String clave = server.arg("clave");
  String sustento = server.arg("sustento");

  char buffer[1024];
  snprintf(buffer, sizeof(buffer), "\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\"",
           num.c_str(), f_inicio.c_str(), f_fin.c_str(), tipo.c_str(),
           sistema.c_str(), equipos.c_str(), bandera.c_str(), observacion.c_str(),
           clave.c_str(), sustento.c_str());
  String nuevaFila = String(buffer);

  bool archivoNuevo = !LittleFS.exists(filename);
  bool actualizado = false;

  if (archivoNuevo) {
    File file = LittleFS.open(filename, FILE_WRITE);
    if (file) {
      file.print("\xEF\xBB\xBF");
      file.println("N°,Fecha inicio,Fecha fin,Tipo de actividad,Sistema afectado,Equipos afectados (normalizados),Bandera del SAD,Observación,Clave informe,Fuentes de sustento");
      file.println(nuevaFila);
      file.close();
    } else {
      server.send(500, "text/plain", "Error al crear el archivo.");
      return;
    }
  } else {
    File original = LittleFS.open(filename, FILE_READ);
    File temporal = LittleFS.open("/temp.csv", FILE_WRITE);

    if (original && temporal) {
      String targetPrefix = "\"" + num + "\",";

      while (original.available()) {
        String linea = original.readStringUntil('\n');
        linea.trim();

        if (linea.length() == 0) continue;

        if (linea.startsWith(targetPrefix)) {
          temporal.println(nuevaFila);
          actualizado = true;
        } else {
          temporal.println(linea);
        }
      }

      if (!actualizado) {
        temporal.println(nuevaFila);
      }

      original.close();
      temporal.close();

      LittleFS.remove(filename);
      LittleFS.rename("/temp.csv", filename);
    } else {
      server.send(500, "text/plain", "Error al modificar la memoria.");
      return;
    }
  }

  String respuesta = "<script>alert('Registro guardado / actualizado con exito!'); window.location='/';</script>";
  server.send(200, "text/html", respuesta);
}

void handleDescargar() {
  if (LittleFS.exists(filename)) {
    File file = LittleFS.open(filename, "r");

    server.sendHeader("Content-Type", "text/csv; charset=utf-8");
    server.sendHeader("Content-Disposition", "attachment; filename=\"Incidentes_registrados.csv\"");
    server.sendHeader("Connection", "close");
    server.streamFile(file, "text/csv");
    file.close();
  } else {
    server.send(404, "text/plain", "Aun no hay registros guardados, vuelve a la pagina principal.");
  }
}

void handleBorrar() {
  if (LittleFS.exists(filename)) {
    LittleFS.remove(filename);
    server.send(200, "text/html", "<script>alert('Registros borrados correctamente.'); window.location='/';</script>");
  } else {
    server.send(200, "text/html", "<script>alert('No hay archivos para borrar.'); window.location='/';</script>");
  }
}

void handleBorrarFila() {
  if (!server.hasArg("num")) {
    server.send(400, "text/plain", "Falta el número de registro.");
    return;
  }

  String num = server.arg("num");
  String targetPrefix = "\"" + num + "\",";

  if (!LittleFS.exists(filename)) {
    server.send(404, "text/plain", "No hay archivo de registros.");
    return;
  }

  File original = LittleFS.open(filename, FILE_READ);
  File temporal = LittleFS.open("/temp.csv", FILE_WRITE);

  bool eliminado = false;

  if (original && temporal) {
    while (original.available()) {
      String linea = original.readStringUntil('\n');
      String lineaTrim = linea;
      lineaTrim.trim();

      if (lineaTrim.length() == 0) continue;

      if (lineaTrim.startsWith(targetPrefix)) {
        eliminado = true;
      } else {
        temporal.println(lineaTrim);
      }
    }

    original.close();
    temporal.close();

    LittleFS.remove(filename);
    LittleFS.rename("/temp.csv", filename);

    if (eliminado) {
      server.send(200, "text/plain", "Registro N° " + num + " eliminado correctamente.");
    } else {
      server.send(404, "text/plain", "No se encontró el registro N° " + num);
    }
  } else {
    server.send(500, "text/plain", "Error al modificar el archivo.");
  }
}

void setup() {
  Serial.begin(115200);

  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("Fallo al inicializar la pantalla"));
    for(;;);
  }

  display.setRotation(2);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("Iniciando WiFi..."));
  display.display();

  if (!LittleFS.begin(true)) {
    Serial.println("Error al montar LittleFS");
    return;
  }
  Serial.println("LittleFS montado correctamente.");

  if (!WiFi.config(local_IP, gateway, subnet, primaryDNS, secondaryDNS)) {
    Serial.println("Fallo al configurar la IP estática");
  }

  WiFi.begin(ssid, password);
  Serial.print("Conectando a WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConexión exitosa!");
  Serial.print("Entra a la página web en tu navegador: http://");
  Serial.println(WiFi.localIP());

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println(F("ESP32-Reinciden"));
  display.print(F("IP: "));
  display.println(WiFi.localIP());
  display.print(F("Puerto: "));
  display.println(80);
  display.display();

  server.on("/", handleRoot);
  server.on("/guardar", HTTP_POST, handleGuardar);
  server.on("/descargar", handleDescargar);
  server.on("/borrar", handleBorrar);
  server.on("/borrar_fila", handleBorrarFila);

  server.begin();
  Serial.println("Servidor HTTP iniciado.");
}

void loop() {
  server.handleClient();
}