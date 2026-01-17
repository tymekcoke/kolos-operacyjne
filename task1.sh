trap 'echo "Ctrl+C -> kill 0"; kill 0; exit 130' INT # Zabijamy oba procesy po ctrl + c

mkfifo potok # Tworzymy potok

czas_zadania="$1"

(
    sleep "$czas_zadania"

    echo "Zadanie wykonane po ${czas_zadania} sekundach!"

    echo "Zadanie wykonane" > potok
) & # Kontynuujemy proces główny bez czekania na subproces

pid_tla=$! // pid ostatniego uruchomionego procesu potomnego

read status_zadania < potok

echo "Odebrano wiadomość"

wait "$pid_tla"

rm -f potok
