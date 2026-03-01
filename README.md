# ❌⭕ Tic-Tac-Toe over Sockets

![Language](https://img.shields.io/badge/language-C-blue.svg)
![API](https://img.shields.io/badge/API-sockets-green.svg)
![Platform](https://img.shields.io/badge/platform-Linux-green.svg)


## 📖 Description  
A simple implementation of the classic **"Tic-Tac-Toe"** game written in pure **C** using the **sockets API**.  
The **server** waits for two players to connect and then automatically starts the match.


## ⚙️ Compilation and start 
- `make`
- `./server`

## Connection for player(example):
- `nc localhost 8888`


## 📋 Example Session 
### server

    ./server
    [01-03-2026 13:30:38][INFO] server is waiting 2 players...
    [01-03-2026 13:30:41][INFO] new connection from 127.0.0.1
    [01-03-2026 13:30:45][INFO] new connection from 127.0.0.1

      |   |  
    --+---+--
      |   |  
    --+---+--
      |   |  

    [01-03-2026 13:30:45][INFO] game has started
    X |   |  
    --+---+--
      |   |  
    --+---+--
      |   |  


### Player
   
    nc localhost 8888

      |   |  
    --+---+--
      |   |  
    --+---+--
      |   |  
    wait move other player, pls :)

    X |   |  
    --+---+--
      |   |  
    --+---+--
      |   |  
    your move: 


## 📄 License
This project is open source and available under the MIT License.
