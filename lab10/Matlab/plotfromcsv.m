% Wczytaj próbki z plików CSV
ref_data   = readmatrix('reference_fir.csv');
cmsis_data = readmatrix('cmsis_fir.csv');

% Wykres porównawczy
plot(ref_data, 'b', 'LineWidth', 1.5);
hold on;
plot(cmsis_data, 'r--', 'LineWidth', 1.5);
xlabel('Próbka');
ylabel('Wartość');
legend('Ref','CMSIS');
grid on;
