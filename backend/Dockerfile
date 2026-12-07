FROM gcc:13-bookworm
WORKDIR /app
COPY . .
RUN g++ -std=c++17 -O2 -Wall -Wextra -I "cafe management system DSA/backend_ccp/cafemanagementsystem" -o cafe_api backend/server.cpp "cafe management system DSA/backend_ccp/cafemanagementsystem/menu.cpp" "cafe management system DSA/backend_ccp/cafemanagementsystem/orders.cpp"
ENV PORT=8080
EXPOSE 8080
CMD ["sh", "-c", "./cafe_api ${PORT:-8080}"]