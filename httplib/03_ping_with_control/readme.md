In this example: 
1. The client connects to a local server.
2. It runs a loop to send GET /ping?number=x requests, where x goes from 0 to ...
3. The server sends a response with the body "pong=x".
4. The client parses the response and prints the result.
