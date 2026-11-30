In this example: 
1. The client connects to a local server and send POST /register to obtain client id. 
Server sends a response with the body "ClientID=x"
2. After that, client runs a loop to send GET "/ping?id=x&num=y requests,
where x is client id and y is ping number.
3. The server sends a response with the body "pong=y".
4. The client parses the response and prints the result.

5. Server controlls time of lase ping from registered client.
If client doesn't ping server for 3 seconds, it's registration is removed.
