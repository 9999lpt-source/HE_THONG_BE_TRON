// ==================== DOC CAC THE HTML ====================

const getId = (id) => {return document.getElementById(id);}
const getClass = (c) => {return document.querySelectorAll(c);}

// kich thuoc man hinh
const winWidth = window.innerWidth;
const winHeight = window.innerHeight;

// cac khung
const frameControls = getId("frame-controls");
const frameDisplay = getId("frame-display");
const frameReport = getId("frame-report");
const frameChartA = getId("frame-chart-a");
const frameChartB = getId("frame-chart-b");
const frameChartC = getId("frame-chart-c");

//cac nut
const btnAutoA = getId("btn-auto-a");
const btnAutoB = getId("btn-auto-b");
const btnAutoC = getId("btn-auto-c");
const btnPumpA = getId("btn-pump-a");
const btnPumpB = getId("btn-pump-b");
const btnPumpC = getId("btn-pump-c");
const btnSetup = getId("btn-setup");
const btnRun = getId("btn-run");
const btnChartA = getId("btn-hide-chart-a");
const btnChartB = getId("btn-hide-chart-b");
const btnChartC = getId("btn-hide-chart-c");

//cac the input
const inputRatioA = getId("input-ratio-a");
const inputRatioB = getId("input-ratio-b");
const inputRatioC = getId("input-ratio-c");
const inputTime = getId("input-time-mixing");
const inputSpeed = getId("input-speed-mixing");

//cac be
const uiTankA = getId("tank-a");
const uiTankB = getId("tank-b");
const uiTankC = getId("tank-c");
const uiTankD = getId("tank-d");
const uiTankE = getId("tank-e");

//muc nuoc
const uiLvWaterA = getId("lv-water-a");
const uiLvWaterB = getId("lv-water-b");
const uiLvWaterC = getId("lv-water-c");
const uiLvWaterD = getId("lv-water-d");
const uiLvWaterE = getId("lv-water-e");

//phan tram muc nuoc
const uiPercentA = getId("percent-a");
const uiPercentB = getId("percent-b");
const uiPercentC = getId("percent-c");
const uiPercentD = getId("percent-d");
const uiPercentE = getId("percent-e");

//cac ong
const classTube = getClass(".tube");
const tubeAD = getId("tube-a-d");
const tubeBD = getId("tube-b-d");
const tubeCD = getId("tube-c-d");
const tubeDE = getId("tube-d-e");
const tubeEOut = getId("tube-e-out");

//cac bieu do
const getContextChartA = getId("chart-a").getContext("2d");
const getContextChartB = getId("chart-b").getContext("2d");
const getContextChartC = getId("chart-c").getContext("2d");

// ==================== DOI TUONG GOC CUA CAC BE ====================
class TankOj {
    constructor (maxWater, lvWater, ratio, auto, pump, heightUI) {
        this.maxWater = maxWater;
        this.lvWater = lvWater;
        this._lvWater = 0;
        this.ratio = ratio;
        this.auto = auto;
        this.pump = pump;
        this.heightUI = heightUI;
    }
    //tinh phan tram
    get percent() {
        if (this.maxWater === 0) return 0;
        return this.lvWater / this.maxWater;
    }
    //cap nhat len giao dien
    upUI(lvWaterUI, percentUI) {
        lvWaterUI.style.height = this.percent * this.heightUI + "px";
        percentUI.innerHTML = Math.round(this.percent * 100) + '%';
    }
    //cap nhat du lieu muc nuoc
    upLvWater(dataLvWater, lvWaterUI, percentUI) {
        this.lvWater = dataLvWater;
        this.upUI(lvWaterUI, percentUI);
    }
    //logic chong tran va qua can
    set lvWater(value) {
        if (value < 0) {this._lvWater = 0; return;}
        else if (value > this.max) {this._lvWater = this.max; return;}
        else {this._lvWater = value;}
    }
    //cap nhat lai gia tri cho lvWater 
    get lvWater() {return this._lvWater;}
}

// ==================== TAO CAC BE NUOC ====================
let tankA = new TankOj(1000, 500, 500, true, false, uiTankA.clientHeight);
let tankB = new TankOj(1000, 1000, 500, true, false, uiTankB.clientHeight);
let tankC = new TankOj(1000, 500, 500, true, false, uiTankC.clientHeight);
let tankD = new TankOj(500, 0, 0, false, false, uiTankD.clientHeight);
let tankE = new TankOj(3000, 0, 0, false, false, uiTankE.clientHeight);

//cap nhat muc nuoc ban dau
tankA.lvWater = 500;
tankB.lvWater = 500;
tankC.lvWater = 500;
tankD.lvWater = 250;
tankE.lvWater = 1500;

//cap nhat len giao dien
tankA.upUI(uiLvWaterA, uiPercentA);
tankB.upUI(uiLvWaterB, uiPercentB);
tankC.upUI(uiLvWaterC, uiPercentC);
tankD.upUI(uiLvWaterD, uiPercentD);
tankE.upUI(uiLvWaterE, uiPercentE);

// ==================== XU LY SU KIEN NHAP VAO CAC THE INPUT ====================
inputTime.oninput = () => inputTime.value = +inputTime.value <= 0 ? 0 : +inputTime.value;
inputSpeed.oninput = () => inputSpeed.value = +inputSpeed.value <= 0 ? 0 : +inputSpeed.value;

const onInputRatio = (tank, input) => {
    input.value = +input.value >= tankD.maxWater ? tankD.maxWater : +input.value;
    input.value = +input.value <= 0 ? 0 : +input.value;
    tank.ratio = +input.value;
}

inputRatioA.oninput = () => onInputRatio(tankA, inputRatioA);
inputRatioB.oninput = () => onInputRatio(tankA, inputRatioB);
inputRatioC.oninput = () => onInputRatio(tankA, inputRatioC);

// ==================== XU LY SU NHAN NUT ====================
//du lieu co dang pA0, aB1

const onClickPump = (tank, text, btn) => {
    const cmd = tank.pump ? `p${text}0` : `p${text}1`;
    sendToESP(cmd);
    btn.classList.remove("on", "off");
    btn.classList.add("dis");
}

const onClickAuto = (tank, text, btn) => {
    const cmd = tank.auto ? `a${text}0` : `a${text}1`;
    sendToESP(cmd);
    btn.classList.remove("on", "off");
    btn.classList.add("dis");
}

btnPumpA.onclick = () => onClickPump(tankA, 'A', btnPumpA);
btnPumpB.onclick = () => onClickPump(tankB, 'B', btnPumpB);
btnPumpC.onclick = () => onClickPump(tankC, 'C', btnPumpC);

btnAutoA.onclick = () => onClickAuto(tankA, 'A', btnAutoA);
btnAutoB.onclick = () => onClickAuto(tankB, 'B', btnAutoB);
btnAutoC.onclick = () => onClickAuto(tankC, 'C', btnAutoC);

btnRun.onclick = () => {
    let ojProcess = {ratioA:tankA.ratio, ratioB:tankB.ratio, ratioC:tankC.ratio, timeProcess: +inputTime.value}
    let jsonProcess = JSON.stringify(ojProcess);
    sendToESP(jsonProcess);
    btnRun.classList.remove("on", "off");
    btnRun.classList.add("dis");
};

// ==================== GIAO TIEP VOI ESP ====================
// ==================== GIAO TIEP VOI ESP ====================
const WS_URL = `ws://192.168.0.200:81/`;
const RECONNECT_INTERVAL = 3000;

let ws;
let isConnected = false;

//ket noi den websocket
const initWebSocket = () => {
    if (ws) ws.close();
    console.log("🔄Đang kết nối... ");
    ws = new WebSocket(WS_URL);
    ws.onopen = onOpen;
    ws.onclose = onClose;
    ws.onmessage = onMessage;
    ws.onerror = onError;
}

//ket noi khi tai trang
window.addEventListener('load', initWebSocket);

// ket noi duoc mo
const onOpen = () => {console.log("✨Kết nối thành công!");}

//ket noi da dong
const onClose = () => {
    console.log('🔐Kết nối đã đóng! Kết nối lại sau 2s');
    setTimeout(initWebSocket, 2000); // Thử kết nối lại sau 2 giây
}

// loi ket noi
const onError = () => {console.log('❌Lỗi WebSocket!');}

//nhan duoc tin hieu
const onMessage = (event) => {
    try {
        const data = JSON.parse(event.data);

        // console.log(data);

        //cap nhat muc nuoc
        tankA.upLvWater(data.lvWaterA, uiLvWaterA, uiPercentA);
        tankB.upLvWater(data.lvWaterB, uiLvWaterB, uiPercentB);
        tankC.upLvWater(data.lvWaterC, uiLvWaterC, uiPercentC);
        tankD.upLvWater(data.lvWaterD, uiLvWaterD, uiPercentD);
        tankE.upLvWater(data.lvWaterE, uiLvWaterE, uiPercentE);

        //cap nhat gia tri bom
        upPump(tankA, data.pumpA, btnPumpA);
        upPump(tankB, data.pumpB, btnPumpB);
        upPump(tankC, data.pumpC, btnPumpC);

        //cap nhat gia tri auto
        upAuto(tankA, data.autoA, btnAutoA);
        upAuto(tankB, data.autoB, btnAutoB);
        upAuto(tankC, data.autoC, btnAutoC);

        //cap nhat quy trinh
        upProcess(data.stepProcess);
    } catch (e) {
        console.log("Esp💬: ", event.data);
    }
}

//ham cap nhat gia tri bom
const upPump = (Oj, dataPump, btnPump) => {
    Oj.pump = dataPump;
    btnPump.classList.remove("on", "off", "dis");
    btnPump.classList.add(dataPump ? "on" : "off");
}

//ham cap nhat gia tri auto
const upAuto = (Oj, dataAuto, btnAuto) => {
    Oj.auto = dataAuto;
    btnAuto.classList.remove("on", "off", "dis");
    btnAuto.classList.add(dataAuto ? "on" : "off");
}

//cap nhat quy trinh
const upProcess = (dataStepProcess) => {
    btnRun.classList.remove("on", "off", "dis");
    btnRun.classList.add(dataStepProcess != 0 ? "dis" : "off");
    classTube.forEach(tube => tube.classList.remove("on"));
    uiLvWaterE.classList.remove("mixing");
    switch (dataStepProcess) {
        case 1: tubeAD.classList.add("on"); break;
        case 2: tubeDE.classList.add("on"); break;
        case 3: tubeBD.classList.add("on"); break;
        case 4: tubeDE.classList.add("on"); break;
        case 5: tubeCD.classList.add("on"); break;
        case 6: tubeDE.classList.add("on"); break;
        case 7: uiLvWaterE.classList.add("mixing"); break;
        case 8:
            tubeEOut.classList.add("on");
            uiLvWaterE.classList.remove("mixing");
            break;
        default:
            classTube.forEach(tube => tube.classList.remove("on"));
    }
}

//gui du lieu den Esp
const sendToESP = (cmd) => {
    if (ws.readyState === ws.OPEN) {
        ws.send(cmd);
        console.log('✅Đã gửi lệnh:', cmd);
    } else {
        console.log('❌Websocket chưa kết nối. Không thể gửi lệnh.');
    }
}

// ==================== BIEU DO MUC NUOC ====================
const showChart = (frame) => {
    frame.classList.remove("hide");
    frameControls.classList.add("off");
    frameDisplay.classList.add("off");
}
uiTankA.onclick = () => showChart(frameChartA);
uiTankB.onclick = () => showChart(frameChartB);
uiTankC.onclick = () => showChart(frameChartC);

const hideChart = (frame) => {
    frame.classList.add("hide");
    frameControls.classList.remove("off");
    frameDisplay.classList.remove("off");
}

btnChartA.onclick = () => hideChart(frameChartA);
btnChartB.onclick = () => hideChart(frameChartB);
btnChartC.onclick = () => hideChart(frameChartC);

//bieu do chinh 
const chartTank = (title) => {
    return {
        type: 'line',
        data: {
            labels: [],
            datasets: [{
                label: title,
                data: [], // Dữ liệu ban đầu
                fill: true,
                borderColor: 'rgb(0, 255, 0)',
                backgroundColor: 'rgba(0, 255, 0, 0.2)', // Thêm màu nền cho vùng fill
                tension: 0.5,
                pointRadius: 5, // Tăng kích thước chấm lên 5px (mặc định là 3)
                pointHoverRadius: 8, // Kích thước chấm khi di chuột qua (thêm cho đẹp)
                pointBackgroundColor: 'rgb(0, 150, 0)', // Màu nền của chấm
                pointBorderColor: 'rgb(255, 255, 255)', // Màu viền của chấm
                pointBorderWidth: 2 // Độ dày viền của chấm
            }]
        },
        options: {
            scales: {
                y: {
                    beginAtZero: true,
                    // Giới hạn giá trị trục Y để biểu đồ không bị nhảy quá xa
                    min: 0,
                    max: 100
                }
            },    
        }
    };
}
const chartA = new Chart(getContextChartA, chartTank("MỰC NƯỚC BỂ A"));
const chartB = new Chart(getContextChartB, chartTank("MỰC NƯỚC BỂ B"));
const chartC = new Chart(getContextChartC, chartTank("MỰC NƯỚC BỂ C"));

const upChart = (chart, lvWater) => {
    const data = chart.data.datasets[0].data;

    const labels = chart.data.labels;
    if (labels.length > 10) {
        data.shift(); 
        labels.shift();
    }

    data.push(lvWater/10);

    const time = new Date();
    labels.push(`${time.getHours()}:${time.getMinutes()}:${time.getSeconds()}`);

    chart.update();
}

const inrervalChart = () => {
    upChart(chartA, tankA.lvWater);
    upChart(chartB, tankB.lvWater);
    upChart(chartC, tankC.lvWater);
}

setInterval(inrervalChart, 1000);

