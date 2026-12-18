<!DOCTYPE html>
<html lang="zh-TW">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>太空射擊遊戲 - 協作平台終極相容版</title>
    <style>
        body {
            margin: 0;
            padding: 0;
            background: #0a0a16;
            color: #fff;
            font-family: 'Arial', sans-serif;
            display: flex;
            justify-content: center;
            align-items: center;
            height: 100vh;
            overflow: hidden;
        }
        canvas {
            border: 3px solid #6f00ff;
            border-radius: 10px;
            box-shadow: 0 0 30px rgba(111, 0, 255, 0.6);
            background: radial-gradient(circle, #101026 0%, #050510 100%);
            outline: none; 
            cursor: pointer;
        }
    </style>
</head>
<body>

    <canvas id="gameCanvas" width="500" height="600" tabindex="0"></canvas>

<script>
// 使用立即執行函數包裹，避免全域變數污染，提高在 iframe 中的安全性
(function() {
    var canvas = document.getElementById("gameCanvas");
    if (!canvas) return;
    var ctx = canvas.getContext("2d");
    if (!ctx) return;

    var WIDTH = canvas.width;
    var HEIGHT = canvas.height;

    // 顏色定義
    var PINK = "#dc9696";
    var PURPLE = "#6f00ff";
    var RED = "#ff3333";
    var YELLOW = "#ffe65a";
    var WHITE = "#ffffff";

    var score = 0;
    var game_over = false;
    var is_started = false; 
    var keysPressed = {};

    // --- 傳統構造函數（取代 class，確保 100% 相容舊瀏覽器與過濾器） ---

    function Player() {
        this.width = 50;
        this.height = 40;
        this.x = WIDTH / 2 - this.width / 2;
        this.y = HEIGHT - 10 - this.height;
        this.speedx = 8;
        this.health = 3;
    }
    Player.prototype.update = function() {
        if (keysPressed["ArrowRight"]) this.x += this.speedx;
        if (keysPressed["ArrowLeft"]) this.x -= this.speedx;

        if (this.x + this.width > WIDTH) this.x = WIDTH - this.width;
        if (this.x < 0) this.x = 0;
    };
    Player.prototype.draw = function() {
        ctx.save();
        ctx.fillStyle = PURPLE;
        ctx.shadowBlur = 15;
        ctx.shadowColor = PURPLE;
        
        ctx.beginPath();
        ctx.moveTo(this.x + this.width / 2, this.y);
        ctx.lineTo(this.x, this.y + this.height);
        ctx.lineTo(this.x + this.width, this.y + this.height);
        ctx.closePath();
        ctx.fill();
        ctx.restore();
    };
    Player.prototype.shoot = function() {
        bullets.push(new Bullet(this.x + this.width / 2, this.y));
    };

    function Rock() {
        this.width = 30;
        this.height = 40;
        this.reset();
    }
    Rock.prototype.reset = function() {
        this.x = Math.random() * (WIDTH - this.width);
        this.y = Math.random() * (-100 - -40) + -40;
        this.speedy = Math.random() * (10 - 2) + 2;
        this.speedx = Math.random() * (3 - -3) + -3;
    };
    Rock.prototype.update = function() {
        this.y += this.speedy;
        this.x += this.speedx;

        if (this.y > HEIGHT || this.x > WIDTH || this.x + this.width < 0) {
            this.reset();
        }
    };
    Rock.prototype.draw = function() {
        ctx.save();
        ctx.fillStyle = RED;
        ctx.shadowBlur = 12;
        ctx.shadowColor = RED;
        ctx.fillRect(this.x, this.y, this.width, this.height);
        ctx.restore();
    };

    function Bullet(x, y) {
        this.width = 6;
        this.height = 20;
        this.x = x - this.width / 2;
        this.y = y;
        this.speedy = -12;
    }
    Bullet.prototype.update = function() {
        this.y += this.speedy;
    };
    Bullet.prototype.draw = function() {
        ctx.save();
        ctx.fillStyle = YELLOW;
        ctx.shadowBlur = 20;
        ctx.shadowColor = YELLOW;
        ctx.fillRect(this.x, this.y, this.width, this.height);
        ctx.restore();
    }

    // --- 遊戲狀態與陣列 ---
    var player;
    var rocks = [];
    var bullets = [];

    function initGame() {
        score = 0;
        game_over = false;
        player = new Player();
        rocks = [];
        bullets = [];
        
        for (var i = 0; i < 8; i++) {
            rocks.push(new Rock());
        }
    }

    function isColliding(rect1, rect2) {
        return rect1.x < rect2.x + rect2.width &&
               rect1.x + rect1.width > rect2.x &&
               rect1.y < rect2.y + rect2.height &&
               rect1.y + rect1.height > rect2.y;
    }

    function drawText(text, size, x, y, color, align) {
        color = color || PINK;
        align = align || "center";
        ctx.font = "bold " + size + "px Arial";
        ctx.fillStyle = color;
        ctx.textAlign = align;
        ctx.textBaseline = "top";
        ctx.fillText(text, x, y);
    }

    // --- 事件監聽（改用傳統 function 寫法） ---

    canvas.addEventListener("click", function() {
        canvas.focus(); 
        if (!is_started) {
            is_started = true;
            initGame();
        }
    });

    canvas.addEventListener("keydown", function(e) {
        if (!is_started) return;
        keysPressed[e.key] = true;

        if (e.key === " " || e.code === "Space") {
            if (!game_over) player.shoot();
            e.preventDefault(); 
        }

        if (e.key === "Enter" && game_over) {
            initGame();
            e.preventDefault();
        }
        
        if(["ArrowUp","ArrowDown","ArrowLeft","ArrowRight"].indexOf(e.key) > -1) {
            e.preventDefault();
        }
    });

    canvas.addEventListener("keyup", function(e) {
        keysPressed[e.key] = false;
    });

    // --- 遊戲主循環 ---

    function gameLoop() {
        ctx.clearRect(0, 0, WIDTH, HEIGHT);

        if (!is_started) {
            // 初始提示畫面
            ctx.fillStyle = "rgba(10, 10, 30, 0.8)";
            ctx.fillRect(0, 0, WIDTH, HEIGHT);
            drawText("太空射擊遊戲", 40, WIDTH / 2, HEIGHT / 3, PINK);
            drawText(" 點擊畫面激活控制 ", 24, WIDTH / 2, HEIGHT / 2, YELLOW);
            drawText("使用 左右方向鍵 移動 / 空白鍵 發射", 16, WIDTH / 2, HEIGHT * 2 / 3, WHITE);
        } else if (!game_over) {
            // 遊戲進行中
            player.update();

            bullets.forEach(function(b) { b.update(); });
            bullets = bullets.filter(function(b) { return b.y + b.height > 0; });

            rocks.forEach(function(r) { r.update(); });

            // 子彈與隕石碰撞
            for (var bIdx = bullets.length - 1; bIdx >= 0; bIdx--) {
                for (var rIdx = rocks.length - 1; rIdx >= 0; rIdx--) {
                    if (isColliding(bullets[bIdx], rocks[rIdx])) {
                        score += 10;
                        bullets.splice(bIdx, 1);
                        rocks[rIdx].reset();
                        break; 
                    }
                }
            }

            // 玩家與隕石碰撞
            for (var rIdx = rocks.length - 1; rIdx >= 0; rIdx--) {
                if (isColliding(player, rocks[rIdx])) {
                    player.health -= 1;
                    rocks[rIdx].reset();
                    if (player.health <= 0) {
                        game_over = true;
                    }
                }
            }

            // 繪製所有精靈
            player.draw();
            bullets.forEach(function(b) { b.draw(); });
            rocks.forEach(function(r) { r.draw(); });

            drawText("Score: " + score, 26, WIDTH / 2, 15, PINK, "center");
            drawText("HP: " + player.health, 26, 20, 15, PINK, "left");

        } else {
            // Game Over 畫面
            ctx.fillStyle = "rgba(255, 255, 255, 0.95)";
            ctx.fillRect(0, 0, WIDTH, HEIGHT);

            drawText("GAME OVER", 55, WIDTH / 2, HEIGHT / 4, "#ff3333");
            drawText("Final Score: " + score, 32, WIDTH / 2, HEIGHT / 2, "#333");
            drawText("Press ENTER to Restart", 20, WIDTH / 2, HEIGHT * 3 / 4, "#666");
        }

        requestAnimationFrame(gameLoop);
    }

    // 啟動動畫
    gameLoop();
})();
</script>

</body>
</html>
