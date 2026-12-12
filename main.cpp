#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <Windows.h>
#include <chrono>

// ЭТАП 2. РАЗБИВКА

std::vector<std::string> splitWords(std::string s) {
	std::vector<std::string> words;
	std::string word;
	
	for (int i = 0; i < s.length(); i++) {
		bool isSep = (s[i] == ' ' || s[i] == '\t' || s[i] == '\n' || s[i] == '\r' ||
			s[i] == '.' || s[i] == ',' || s[i] == '!' ||
			s[i] == '?' || s[i] == ';' || s[i] == ':');
		if (!isSep) {
			word += s[i];
		}
		else if (word != "") {
			words.push_back(word);
			word = "";
		}
	}

	if (word != "") {
		words.push_back(word);
	}

	return words;
}

// ЭТАП 3. РЕДАКТИРОВАНИЕ ТЕКСТА

// Удаление лишних пробелов
std::string removeSpaces(std::string s) {
	std::string result;
	
	for (int i = 0; i < (int)s.length(); i++) {
		if (s[i] == ' ') {
			// пробел в начале строки
			if (result == "") continue;

			// пробел перед знаком препинания
			if (i + 1 < (int)s.length()) {
				char next = s[i + 1];
				if (next == '.' || next == ',' || next == '!' ||
					next == '?' || next == ';' || next == ':') {
					continue;
				}
			}

			// два пробела подряд
			if (result[result.length() - 1] == ' ') continue;
		}
		result += s[i];
	}

	// убираем пробел в конце
	while (result != "" && result[result.length() - 1] == ' ') {
		result.pop_back(); // удаляет последний символ
	}

	return result;
}

std::string removePunct(std::string s) {
	std::string result;

	for (int i = 0; i < (int)s.length(); i++) {
		// троеточие оставляем как есть
		if (s[i] == '.' && i + 2 < (int)s.length() &&
			s[i + 1] == '.' && s[i + 2] == '.') {
			result += "...";
			i += 2;
			continue;
		}

		// одинаковые знаки подряд — схлопываем
		if (s[i] == '.' || s[i] == ',' || s[i] == '!' ||
			s[i] == '?' || s[i] == ';' || s[i] == ':') {
			if (result != "" && result[result.length() - 1] == s[i]) continue;
		}

		result += s[i];
	}

	return result;
}

std::string correctRegister(std::string s) {
	std::string result = s;

	// всё в нижний регистр (латиница)
	for (int i = 0; i < (int)result.length(); i++) {
		if (result[i] >= 'A' && result[i] <= 'Z') {
			result[i] = result[i] + 32;
		}
	}

	// первую букву — заглавной
	for (int i = 0; i < (int)result.length(); i++) {
		if (result[i] >= 'a' && result[i] <= 'z') {
			result[i] = result[i] - 32;
			break;
		}
		if (result[i] >= 'A' && result[i] <= 'Z') {
			break;
		}
	}

	return result;
}

// ЭТАП 4.
// Обратный порядок слов
std::vector<std::string> reverseWords(std::vector<std::string> words) {
	std::vector<std::string> result;

	for (int i = (int)words.size() - 1; i >= 0; i--)
		result.push_back(words[i]);

	return result;
}

std::string toLower(std::string s) {
	std::string result = s;
	for (int i = 0; i < (int)result.length(); i++) {
		if (result[i] >= 'A' && result[i] <= 'Z') {
			result[i] = result[i] + 32;
		}
	}
	return result;
}

// Сортировка слов по алфавиту (игнорируя регистр)
std::vector<std::string> sortWords(std::vector<std::string> words) {
	for (int i = 0; i < (int)words.size(); i++) {
		for (int j = 0; j < (int)words.size() - 1; j++) {
			// Сравниваем копии в нижнем регистре
			if (toLower(words[j]) > toLower(words[j + 1])) {
				std::string temp = words[j];
				words[j] = words[j + 1];
				words[j + 1] = temp;
			}
		}
	}
	return words;
}

bool hasDigit(std::string w) {
	for (int i = 0; i < (int)w.length(); i++) {
		if (w[i] >= '0' && w[i] <= '9') return true;
	}
	return false;
}

bool hasDuplicateLetters(std::string w) {
	for (int i = 0; i < (int)w.length(); i++) {
		char a = w[i];
		if (a >= 'A' && a <= 'Z') a = a + 32;
		for (int j = i + 1; j < (int)w.length(); j++) {
			char b = w[j];
			if (b >= 'A' && b <= 'Z') b = b + 32;
			if (a == b) return true;
		}
	}
	return false;
}

bool firstLetterRepeats(std::string w) {
	if (w == "") return false;
	char first = w[0];
	if (first >= 'A' && first <= 'Z') first = first + 32;
	for (int i = 1; i < (int)w.length(); i++) {
		char c = w[i];
		if (c >= 'A' && c <= 'Z') c = c + 32;
		if (c == first) return true;
	}
	return false;
}

std::vector<std::string> filterNoDigits(std::vector<std::string> words) {
	std::vector<std::string> result;
	for (int i = 0; i < (int)words.size(); i++) {
		if (!hasDigit(words[i])) result.push_back(words[i]);
	}
	return result;
}

std::vector<std::string> filterDuplicateLetters(std::vector<std::string> words) {
	std::vector<std::string> result;
	for (int i = 0; i < (int)words.size(); i++) {
		if (hasDuplicateLetters(words[i])) result.push_back(words[i]);
	}
	return result;
}

std::vector<std::string> filterFirstLetterRepeats(std::vector<std::string> words) {
	std::vector<std::string> result;
	for (int i = 0; i < (int)words.size(); i++) {
		if (firstLetterRepeats(words[i])) result.push_back(words[i]);
	}
	return result;
}

void groupWords(std::vector<std::string> words,
	std::vector<std::string>& onlyLetters,
	std::vector<std::string>& onlyDigits,
	std::vector<std::string>& mixed) {
	onlyLetters.clear();
	onlyDigits.clear();
	mixed.clear();

	for (int i = 0; i < (int)words.size(); i++) {
		bool hasL = false;
		bool hasD = false;
		for (int k = 0; k < (int)words[i].length(); k++) {
			char c = words[i][k];
			if (c >= '0' && c <= '9') hasD = true;
			else hasL = true;
		}
		if (hasL && hasD) mixed.push_back(words[i]);
		else if (hasD)    onlyDigits.push_back(words[i]);
		else              onlyLetters.push_back(words[i]);
	}
}

// ==========================================
// ЭТАП 5. ЗАДАНИЯ НА ПРЕОБРАЗОВАНИЕ СЛОВ
// ==========================================

// 1. Первая буква -> прописная (для каждого слова)
std::vector<std::string> capitalizeWords(std::vector<std::string> words) {
	std::vector<std::string> result = words;
	for (int i = 0; i < (int)result.size(); i++) {
		if (result[i] != "") {
			if (result[i][0] >= 'a' && result[i][0] <= 'z') {
				result[i][0] = result[i][0] - 32;
			}
		}
	}
	return result;
}

// 2. Длина каждого слова (вывод в консоль)
void printWordLengths(std::vector<std::string> words) {
	for (int i = 0; i < (int)words.size(); i++) {
		std::cout << words[i] << " - " << words[i].length() << " симв." << std::endl;
	}
}

// 3. Удаление заданного набора символов
std::vector<std::string> removeChars(std::vector<std::string> words, std::string charsToRemove) {
	std::vector<std::string> result;
	for (int i = 0; i < (int)words.size(); i++) {
		std::string newWord = "";
		for (int j = 0; j < (int)words[i].length(); j++) {
			bool remove = false;
			for (int k = 0; k < (int)charsToRemove.length(); k++) {
				if (words[i][j] == charsToRemove[k]) {
					remove = true;
					break;
				}
			}
			if (!remove) newWord += words[i][j];
		}
		result.push_back(newWord);
	}
	return result;
}

// 4. Замена цифр на буквы (1->a, 2->b ... 9->i,)
std::vector<std::string> replaceDigitsWithLetters(std::vector<std::string> words) {
	std::vector<std::string> result = words;
	for (int i = 0; i < (int)result.size(); i++) {
		for (int j = 0; j < (int)result[i].length(); j++) {
			if (result[i][j] >= '1' && result[i][j] <= '9') {
				// '1' (49) -> 'a' (97), разница 48
				result[i][j] = result[i][j] + 48;
			}
		}
	}
	return result;
}

// 5. Перенос цифр в конец слова (ab12c -> abc12)
std::vector<std::string> moveDigitsToEnd(std::vector<std::string> words) {
	std::vector<std::string> result;
	for (int i = 0; i < (int)words.size(); i++) {
		std::string letters = "";
		std::string digits = "";
		for (int j = 0; j < (int)words[i].length(); j++) {
			if (words[i][j] >= '0' && words[i][j] <= '9') {
				digits += words[i][j];
			}
			else {
				letters += words[i][j];
			}
		}
		result.push_back(letters + digits);
	}
	return result;
}

// 6. Вертикальный вывод каждого слова
void printVertically(std::vector<std::string> words) {
	std::cout << "Вертикальный вывод:" << std::endl;
	for (int i = 0; i < (int)words.size(); i++) {
		std::cout << "Слово: " << words[i] << std::endl;
		for (int j = 0; j < (int)words[i].length(); j++) {
			std::cout << "  " << words[i][j] << std::endl;
		}
	}
}

// 7. Вывод в 2-3 колонки с выравниванием по правому краю
void printColumns(std::vector<std::string> words, int columns) {
	std::cout << "Вывод в колонки:" << std::endl;
	int total = words.size();
	int rows = (total + columns - 1) / columns; // округление вверх
	int maxLength = 15; // фиксированная ширина колонки

	for (int i = 0; i < rows; i++) {
		for (int c = 0; c < columns; c++) {
			int index = i + c * rows; // заполнение по столбцам
			if (index < total) {
				// Выравнивание по правому краю
				for (int s = 0; s < maxLength - (int)words[index].length(); s++) {
					std::cout << " ";
				}
				std::cout << words[index];
			}
		}
		std::cout << std::endl;
	}
}
// ==========================================
// ЭТАП 6. РЕАЛИЗАЦИЯ ТРЁХ АЛГОРИТМОВ ПОИСКА
// ==========================================

// 1. Линейный поиск (наивный)
std::vector<int> linearSearch(std::string text, std::string pattern) {
	std::vector<int> positions;
	if (pattern == "") return positions;

	int n = (int)text.length();
	int m = (int)pattern.length();

	for (int i = 0; i <= n - m; i++) {
		bool match = true;
		for (int j = 0; j < m; j++) {
			if (text[i + j] != pattern[j]) {
				match = false;
				break;
			}
		}
		if (match) {
			positions.push_back(i);
		}
	}
	return positions;
}

// 2. КМП (Кнута-Морриса-Пратта)
// 2.1 Построение префикс-функции
std::vector<int> buildPrefixFunction(std::string pattern) {
	std::vector<int> pi(pattern.length(), 0);
	for (int i = 1; i < (int)pattern.length(); i++) {
		int j = pi[i - 1];
		while (j > 0 && pattern[i] != pattern[j]) {
			j = pi[j - 1];
		}
		if (pattern[i] == pattern[j]) {
			j++;
		}
		pi[i] = j;
	}
	return pi;
}

// 2.2 Поиск КМП
std::vector<int> kmpSearch(std::string text, std::string pattern) {
	std::vector<int> positions;
	if (pattern == "") return positions;

	std::vector<int> pi = buildPrefixFunction(pattern);
	int j = 0;
	for (int i = 0; i < (int)text.length(); i++) {
		while (j > 0 && text[i] != pattern[j]) {
			j = pi[j - 1];
		}
		if (text[i] == pattern[j]) {
			j++;
		}
		if (j == (int)pattern.length()) {
			positions.push_back(i - j + 1);
			j = pi[j - 1];
		}
	}
	return positions;
}

// 3. Бойер-Мур (с таблицей плохого символа)
// 3.1 Построение таблицы плохого символа
std::vector<int> buildBadCharTable(std::string pattern) {
	std::vector<int> table(256, -1); // таблица на весь ASCII
	for (int i = 0; i < (int)pattern.length(); i++) {
		table[(unsigned char)pattern[i]] = i;
	}
	return table;
}

// 3.2 Поиск Бойера-Мура
std::vector<int> bmSearch(std::string text, std::string pattern) {
	std::vector<int> positions;
	if (pattern == "") return positions;

	std::vector<int> badChar = buildBadCharTable(pattern);
	int m = (int)pattern.length();
	int n = (int)text.length();
	int shift = 0;

	while (shift <= n - m) {
		int j = m - 1;
		// Сравниваем справа налево
		while (j >= 0 && pattern[j] == text[shift + j]) {
			j--;
		}

		if (j < 0) {
			// Полное совпадение
			positions.push_back(shift);
			// Сдвиг для поиска следующих вхождений
			shift += (shift + m < n) ? m - badChar[(unsigned char)text[shift + m]] : 1;
		}
		else {
			// Несовпадение: сдвигаем по таблице
			int bad = badChar[(unsigned char)text[shift + j]];
			shift += (j - bad > 1) ? j - bad : 1;
		}
	}
	return positions;
}

// Вспомогательная функция для замеров и вывода
void runBenchmark(std::string text, std::string pattern, std::string testName) {
	// Проверяем, что все алгоритмы дают одинаковый результат
	std::vector<int> resLinear = linearSearch(text, pattern);
	std::vector<int> resKMP = kmpSearch(text, pattern);
	std::vector<int> resBM = bmSearch(text, pattern);

	if (resLinear.size() != resKMP.size() || resLinear.size() != resBM.size()) {
		std::cout << "ОШИБКА: Алгоритмы нашли разное количество вхождений!" << std::endl;
	}

	// Замеряем Линейный поиск (усредняем по 3 прогонам для коротких, 1 для длинных)
	int iterations = (text.length() < 5000) ? 3 : 1;

	auto start = std::chrono::high_resolution_clock::now();
	for (int i = 0; i < iterations; i++) linearSearch(text, pattern);
	auto end = std::chrono::high_resolution_clock::now();
	double timeLinear = std::chrono::duration<double, std::milli>(end - start).count() / iterations;

	// Замеряем КМП
	start = std::chrono::high_resolution_clock::now();
	for (int i = 0; i < iterations; i++) kmpSearch(text, pattern);
	end = std::chrono::high_resolution_clock::now();
	double timeKMP = std::chrono::duration<double, std::milli>(end - start).count() / iterations;

	// Замеряем Бойера-Мура
	start = std::chrono::high_resolution_clock::now();
	for (int i = 0; i < iterations; i++) bmSearch(text, pattern);
	end = std::chrono::high_resolution_clock::now();
	double timeBM = std::chrono::duration<double, std::milli>(end - start).count() / iterations;

	// Выводим строку таблицы
	std::cout << testName << " | "
		<< "Линейный: " << timeLinear << " мс | "
		<< "КМП: " << timeKMP << " мс | "
		<< "БМ: " << timeBM << " мс" << std::endl;
}
// Вспомогательная функция для вывода позиций
void printPositions(std::vector<int> pos, std::string title) {
	std::cout << title << ": ";
	if (pos.empty()) {
		std::cout << "не найдено";
	}
	else {
		for (int i = 0; i < (int)pos.size(); i++) {
			std::cout << pos[i] << " ";
		}
	}
	std::cout << std::endl;
}

// ==========================================
// ЭТАП 8. ИНДИВИДУАЛЬНОЕ ЗАДАНИЕ
// Удаление дубликатов слов (оставить только первое вхождение)
// ==========================================
std::vector<std::string> removeDuplicates(std::vector<std::string> words) {
	std::vector<std::string> result;

	for (int i = 0; i < (int)words.size(); i++) {
		bool isDuplicate = false;

		// Проверяем, встречалось ли это слово РАНЬШЕ в результирующем векторе
		for (int j = 0; j < (int)result.size(); j++) {
			if (words[i] == result[j]) {
				isDuplicate = true; // Нашли! Значит, слово уже было
				break;
			}
		}

		// Если это не дубликат — добавляем в результат
		if (!isDuplicate) {
			result.push_back(words[i]);
		}
	}

	return result;
}
// Вывод вектора слов
void printWords(std::vector<std::string> words, std::string title) {
	std::cout << title << ": ";
	for (int i = 0; i < (int)words.size(); i++) {
		std::cout << words[i] << " ";
	}
	std::cout << std::endl;
}

int main() {
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);

	std::string s = "";
	std::string pattern = "";
	int choice = -1;

	// Главный цикл меню
	while (true) {
		std::cout << "\n========== ГЛАВНОЕ МЕНЮ ==========" << std::endl;
		std::cout << "1. Ввести текст с клавиатуры" << std::endl;
		std::cout << "2. Загрузить текст из файла" << std::endl;
		std::cout << "3. Показать текущий текст" << std::endl;
		std::cout << "4. Обработка текста (Этап 3)" << std::endl;
		std::cout << "5. Задания на выборку (Этап 4)" << std::endl;
		std::cout << "6. Преобразование слов (Этап 5)" << std::endl;
		std::cout << "7. Поиск подстроки (Этап 6)" << std::endl;
		std::cout << "8. Сравнение алгоритмов поиска (Этап 7)" << std::endl;
		std::cout << "9. Удаление дубликатов слов (Этап 8 - Индивидуальное)" << std::endl;
		std::cout << "0. Выход" << std::endl;
		std::cout << "==================================" << std::endl;
		std::cout << "Ваш выбор: ";

		std::cin >> choice;

		// Защита от ввода букв
		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			std::cout << "Ошибка: нужно ввести число!" << std::endl;
			continue;
		}
		std::cin.ignore(); // очистка буфера после ввода числа

		if (choice == 0) {
			std::cout << "Выход из программы." << std::endl;
			break;
		}

		// --- ПУНКТ 1: Ввод с клавиатуры ---
		else if (choice == 1) {
			std::cout << "Введите строку: ";
			std::getline(std::cin, s);
			if (s == "") std::cout << "Строка пуста!" << std::endl;
			else std::cout << "Текст сохранён, длина = " << s.length() << std::endl;
		}

		// --- ПУНКТ 2: Загрузка из файла ---
		else if (choice == 2) {
			std::string filename;
			std::cout << "Введите имя файла: ";
			std::getline(std::cin, filename);
			std::ifstream file(filename.c_str());
			if (!file.is_open()) {
				std::cout << "Не удалось открыть файл!" << std::endl;
			}
			else {
				s = "";
				std::string line;
				while (std::getline(file, line)) s += line + " ";
				file.close();
				if (s == "") std::cout << "Файл пуст!" << std::endl;
				else std::cout << "Файл загружен, длина = " << s.length() << std::endl;
			}
		}

		// --- ПУНКТ 3: Показать текст ---
		else if (choice == 3) {
			if (s == "") std::cout << "Сначала введите текст (п. 1 или 2)!" << std::endl;
			else std::cout << "Текущий текст:\n" << s << std::endl;
		}

		// --- ПУНКТ 4: Этап 3 ---
		else if (choice == 4) {
			if (s == "") { std::cout << "Сначала введите текст!" << std::endl; }
			else {
				std::string tmp = s;
				tmp = removeSpaces(tmp);
				tmp = removePunct(tmp);
				tmp = correctRegister(tmp);
				std::cout << "Было:  " << s << std::endl;
				std::cout << "Стало: " << tmp << std::endl;

				std::cout << "Применить изменения? (1 - да, 0 - нет): ";
				int apply;
				std::cin >> apply;
				std::cin.ignore();
				if (apply == 1) { s = tmp; std::cout << "Изменения применены." << std::endl; }
			}
		}

		// --- ПУНКТ 5: Этап 4 ---
		else if (choice == 5) {
			if (s == "") { std::cout << "Сначала введите текст!" << std::endl; }
			else {
				std::string cleanS = removeSpaces(s);
				cleanS = removePunct(cleanS);
				cleanS = correctRegister(cleanS);
				std::vector<std::string> words = splitWords(cleanS);

				std::cout << "\n=== ЭТАП 4 ===" << std::endl;
				printWords(reverseWords(words), "Обратный порядок");
				printWords(sortWords(words), "Сортировка пузырьком");
				printWords(filterNoDigits(words), "Слова без цифр");
				printWords(filterDuplicateLetters(words), "Слова с повторяющимися буквами");
				printWords(filterFirstLetterRepeats(words), "Первая буква повторяется");

				std::vector<std::string> letters, digits, mixed;
				groupWords(words, letters, digits, mixed);
				printWords(letters, "Только буквы");
				printWords(digits, "Только цифры");
				printWords(mixed, "Буквы + цифры");
			}
		}

		// --- ПУНКТ 6: Этап 5 ---
		else if (choice == 6) {
			if (s == "") { std::cout << "Сначала введите текст!" << std::endl; }
			else {
				std::string cleanS = removeSpaces(s);
				cleanS = removePunct(cleanS);
				cleanS = correctRegister(cleanS);
				std::vector<std::string> words = splitWords(cleanS);

				std::cout << "\n=== ЭТАП 5 ===" << std::endl;
				printWords(capitalizeWords(words), "1. С заглавной буквы");
				std::cout << "\n. Длины слов:" << std::endl;
				printWordLengths(words);
				printWords(removeChars(words, "aeiouAEIOU"), "3. Без гласных");
				printWords(replaceDigitsWithLetters(words), "4. Замена цифр на буквы");
				printWords(moveDigitsToEnd(words), "5. Цифры в конце");
				std::cout << "\n6. Вертикальный вывод:" << std::endl;
				printVertically(words);
				std::cout << "\n7. В колонки:" << std::endl;
				printColumns(words, 3);
			}
		}

		// --- ПУНКТ 7: Этап 6 ---
		else if (choice == 7) {
			if (s == "") { std::cout << "Сначала введите текст!" << std::endl; }
			else {
				std::cout << "Введите подстроку для поиска: ";
				std::getline(std::cin, pattern);
				if (pattern == "") std::cout << "Подстрока пуста!" << std::endl;
				else {
					std::cout << "\n=== ЭТАП 6 ===" << std::endl;
					printPositions(linearSearch(s, pattern), "Линейный поиск");
					printPositions(kmpSearch(s, pattern), "КМП");
					printPositions(bmSearch(s, pattern), "Бойер-Мур");
				}
			}
		}

		// --- ПУНКТ 8: Этап 7 (Замеры времени) ---
		else if (choice == 8) {
			if (s == "") { std::cout << "Сначала введите текст!" << std::endl; }
			else {
				std::cout << "\n=== ЭТАП 7. Замеры времени ===" << std::endl;

				std::string text1000 = "";
				while (text1000.length() < 1000) text1000 += s + " ";
				text1000 = text1000.substr(0, 1000);

				std::string text100000 = "";
				while (text100000.length() < 100000) text100000 += s + " ";
				text100000 = text100000.substr(0, 100000);

				std::string pattern5 = "hello";
				if (pattern.length() >= 5) pattern5 = pattern.substr(0, 5);

				std::string pattern20 = "";
				while (pattern20.length() < 20) pattern20 += pattern;
				pattern20 = pattern20.substr(0, 20);

				std::cout << "Тест 1: Текст 1000 символов, образец 5 символов" << std::endl;
				runBenchmark(text1000, pattern5, "Тест 1");

				std::cout << "Тест 2: Текст 1000 символов, образец 20 символов" << std::endl;
				runBenchmark(text1000, pattern20, "Тест 2");

				std::cout << "Тест 3: Текст 100000 символов, образец 5 символов" << std::endl;
				runBenchmark(text100000, pattern5, "Тест 3");

				std::cout << "Тест 4: Текст 100000 символов, образец 20 символов" << std::endl;
				runBenchmark(text100000, pattern20, "Тест 4");
			}
		}

		// --- ПУНКТ 9: Этап 8 (Индивидуальное задание) ---
		else if (choice == 9) {
			if (s == "") { std::cout << "Сначала введите текст!" << std::endl; }
			else {
				std::string cleanS = removeSpaces(s);
				cleanS = removePunct(cleanS);
				cleanS = correctRegister(cleanS);
				std::vector<std::string> words = splitWords(cleanS);

				std::cout << "\n=== ЭТАП 8: УДАЛЕНИЕ ДУБЛИКАТОВ ===" << std::endl;
				printWords(words, "Исходные слова");
				printWords(removeDuplicates(words), "Без дубликатов");
			}
		}

		else {
			std::cout << "Неверный пункт меню!" << std::endl;
		}
	}

	return 0;
}