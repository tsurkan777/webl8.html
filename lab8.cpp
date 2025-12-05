<!DOCTYPE html>
<html lang="uk">
<head>
<meta charset="UTF-8">
<title>Canvas – Анімовані фігури</title>
<style>
    body {
        background: #111;
        display: flex;
        flex-direction: column;
        align-items: center;
        padding-top: 20px;
        font-family: Arial;
        color: white;
    }
    canvas {
        border: 2px solid white;
        background: #000;
    }
    button {
        margin-top: 15px;
        padding: 10px 20px;
        font-size: 16px;
    }
</style>
</head>
<body>

<h2>8 Лабораторна</h2>

<canvas id="c" width="700" height="350"></canvas>

<script>
const canvas = document.getElementById("c");
const ctx = canvas.getContext("2d");

let t = 0;

// === Рух кожної фігури (офсети) ===
let move = {
    topRect: 0,
    leftRect: 0,
    rightRect: 0,
    circleTop: 0,
    circleBottom: 0,
    triangle: 0,
};

// === Анімований градієнт ===
function getGradient() {
    let g = ctx.createLinearGradient(0, 0, canvas.width, canvas.height);
    g.addColorStop(0, `hsl(${(t*20)%360}, 100%, 50%)`);
    g.addColorStop(1, `hsl(${(t*20+180)%360}, 100%, 50%)`);
    return g;
}

// === Малювання ===
function draw() {
    ctx.clearRect(0,0,canvas.width,canvas.height);

    ctx.fillStyle = getGradient();

    // Верхній великий прямокутник (рухається вправо-вліво)
    ctx.fillRect(200 + Math.sin(t)*20, 20, 200, 40);

    // Лівий верхній прямокутник
    ctx.fillRect(60 + Math.cos(t*0.8)*25, 100, 130, 40);

    // Правий верхній квадрат
    ctx.fillRect(480 + Math.sin(t*0.5)*30, 110, 50, 50);

    // Нижні прямокутники
    ctx.fillRect(120 + Math.sin(t*1.2)*30, 220, 70, 40);
    ctx.fillRect(500 + Math.cos(t*1.1)*20, 220, 60, 40);

    // Лівий нижній маленький квадрат
    ctx.fillRect(160 + Math.cos(t*1.6)*20, 170, 40, 40);

    // Верхнє велике коло
    drawCircle(390 + Math.sin(t)*40, 120 + Math.cos(t)*10, 50);

    // Нижнє велике коло
    drawCircle(280 + Math.cos(t*0.7)*40, 240 + Math.sin(t*0.9)*20, 50);

    // Трикутник (підстрибує)
    drawTriangle(260, 80 + Math.sin(t*1.5)*20);
}

function drawCircle(x, y, r) {
    ctx.beginPath();
    ctx.arc(x, y, r, 0, Math.PI*2);
    ctx.fillStyle = getGradient();
    ctx.fill();
}

function drawTriangle(x, y) {
    ctx.beginPath();
    ctx.moveTo(x, y);
    ctx.lineTo(x - 50, y + 90);
    ctx.lineTo(x + 50, y + 90);
    ctx.closePath();
    ctx.fillStyle = getGradient();
    ctx.fill();
}

// === Анімація ===
function animate() {
    t += 0.02;
    draw();
    requestAnimationFrame(animate);
}

animate();
</script>

</body>
</html>
