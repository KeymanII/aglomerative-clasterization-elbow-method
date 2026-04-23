
#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <string>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <chrono>
#include <queue>
#include <unordered_map>
#include <istream>
#include <iterator>
#include <SFML/Graphics.hpp>
using namespace std;

vector<int> factorize(int n, bool return_only_one = false) {
	vector<int> res;
	vector<int> res_0;
	while (n % 2 == 0) {
		res.push_back(2);
		n /= 2;
	}

	for (int i = 3; i * i <= n; i += 2) {
		while (n % i == 0) {
			res.push_back(i);
			n /= i;
		}
	}
	if (n > 1) {
		res.push_back(n);
	}
	if (res.size() > 1) {
		res_0.push_back(res[0]);
	}
	else {
		res_0.push_back(1);
	}
	if (return_only_one) {
		return res_0;
	}
	return res;
}

bool is_prime(int n) {
	if (n <= 1) return false;
	if (n == 2) return true;
	if (n % 2 == 0) return false;

	for (int i = 3; i * i <= n; i += 2) {
		if (n % i == 0) return false;
	}
	return true;
}


int count_prime_divisors(int n) {
	if (n <= 1) return 0;

	int count = 0;
	while (n % 2 == 0) {
		count++;
		n /= 2;
	}
	for (int i = 3; i * i <= n; i += 2) {
		while (n % i == 0) {
			count++;
			n /= i;
		}
	}
	if (n > 1) {
		count++;
	}

	return count;
}


vector<vector<string>> readCSV(const string& filename) {
	vector<vector<string>> data;
	std::ifstream file(filename);
	if (!file.is_open()) {
		std::cerr << "Failed to open file: " << filename << std::endl;
		return data;
	}
	string line;
	while (std::getline(file, line)) {
		vector<string> row;
		stringstream ss(line);
		string cell;
		while (getline(ss, cell, ',')) {
			row.push_back(cell);
		}
		data.push_back(row);
	}
	file.close();
	return data;
}


void analyze_numbers(int limit, const string& filename) {
	ofstream outfile(filename);
	outfile << "n,k" << endl;

	int count_numbers = 0; 

	for (int n = 1; n <= limit; n++) {
		int divisor_count = count_prime_divisors(n);

		if (divisor_count > 5) {
			count_numbers++;
			vector<int> factors = factorize(n);
			outfile << n << "," << divisor_count << ",";
			outfile << endl;

		}
	}

	outfile.close();
}


vector<pair<int, int>> readNumbersFromCSV(const string& filename) {
	vector<pair<int, int>> result;
	ifstream infile(filename);

	if (!infile.is_open()) {
		cerr << "не удалось открыть файл " << filename << endl;
		return result;
	}

	string line;

	if (getline(infile, line)) {
	}

	while (getline(infile, line)) {
		if (line.empty()) continue; 

		stringstream ss(line);
		string token;

		if (!getline(ss, token, ',')) continue;
		int n = stoi(token);


		if (!getline(ss, token, ',')) continue;
		int k = stoi(token);


		result.push_back(make_pair(n, k));
	}

	infile.close();
	return result;
}


vector<pair<double, double>> readfeaturesFromCSV(const string& filename) {
	vector<pair<double, double>> result;
	ifstream infile(filename);

	if (!infile.is_open()) {
		cerr << "не удалось открыть файл " << filename << endl;
		return result;
	}

	string line;

	if (getline(infile, line)) {
	}

	while (getline(infile, line)) {
		if (line.empty()) continue;

		stringstream ss(line);
		string token;
		if (!getline(ss, token, ',')) continue;

		if (!getline(ss, token, ',')) continue;
		replace(token.begin(), token.end(), '.', ',');
		double fsc = stod(token);


		if (!getline(ss, token, ',')) continue;
		replace(token.begin(), token.end(), '.', ',');
		double ssc = stod(token);


		result.push_back(make_pair(fsc, ssc));
	}

	infile.close();
	return result;
}

pair<int, std::vector<int>> solution(int N, vector<pair<int, int>> nums, int one_perc_dat = 100) { //аппроксимация предзаписанным файлом
	bool nearest_minus_seen, nearest_plus_seen;
	int best_k = 1;
	int limit = one_perc_dat;
	int factorn = factorize(N).size();
	int best_omega = 0;
	int cur_num = 0;
	int best_div = 0, best_n = 0;
	for (int i = 0; i < nums.size() - 1; i++) {
		cur_num = nums[i].first;
		if ((cur_num - N <= 0) and (nums[i + 1].first - N > 0)) {
			
			if (nums[i].second >= nums[i + 1].second) {
				best_n = nums[i].first;
				best_div = nums[i].second;
			}
			else {
				best_n = nums[i + 1].first;
				best_div = nums[i + 1].second;
			}
			break;
		}
	}
	return {best_n, factorize(best_n)};
}


int first_method(double number,  double oneperc_dat = 100) { //аппроксимация через двойки плюс простое(результат может давать не только простые числа)
	int f2_approx = 1, approxed_number = 1, rounding_digits = 1;
	double valid_range_open = number - oneperc_dat;
	double valid_range_close = number + oneperc_dat;
	bool overflow = false;
	while (number > 2) {
		number /= 2;
		f2_approx *= 2;
	}
	while (not((number <= approxed_number) && (approxed_number >= valid_range_close))) {
		f2_approx /= 2;
		rounding_digits *= 2;
		approxed_number = round(rounding_digits * number) * f2_approx;

	}
	return approxed_number;
	
}


struct Point {
	double x, y, n; 

	double p(const Point& other) const {
		double dx, dy;
		dx = x - other.x;
		dy = y - other.y;
		return sqrt(dx*dx + dy*dy);
	}

	bool operator==(const Point& other) const {  
		const double eps = 1e-10;
		return abs(x - other.x) < eps &&
			abs(y - other.y) < eps &&
			n == other.n;
	}
};


double count_centroid(double x1, double x2, int n1, int n2) {
	return (x1 * n1 + x2 * n2) / (n1 + n2);
}


namespace std {
	template <>
	struct hash<Point> {
		size_t operator()(const Point& p) const {
			size_t h1 = hash<double>{}(p.x);
			size_t h2 = hash<double>{}(p.y);
			size_t h3 = hash<int>{}(p.n);

			return h1 ^ (h2 << 1) ^ (h3 << 2);
		}
	};
	bool operator==(const pair<Point, Point>& lhs, const pair<Point, Point>& rhs) {
		return lhs.first == rhs.first && lhs.second == rhs.second;
	}
}


namespace std {
	template <>
	struct hash<pair<Point, Point>> {
		size_t operator()(const pair<Point, Point>& p) const {
			size_t h1 = hash<Point>{}(p.first);
			size_t h2 = hash<Point>{}(p.second);

			return h1 ^ (h2 << 1);
		}
	};
}


vector<pair<double, int>> modified_centroid(vector<pair<double, double>> &data) { //Для оптимизации  планировал использовать kd-деревья. Лучше всего про них написано в учебнике яндекса по мл в параграфе "метрические методы".
	vector<Point> points;
	Point new_centroid, p1, p2;
	int l = data.size();
	pair<int, int> min_pair;
	double min_metric = pow(10, 9);
	unordered_map<pair<Point, Point>, double> p_points;
	double metric;
	double w = 0.7;
	int iter = 0, n1, n2;
	vector<pair<double, int>> Fi;
	pair<Point, Point> pair_dots;

	for (int i = 0; i < l; i++) {
		Point pint;
		pint.x = data[i].first;
		pint.y = data[i].second;
		pint.n = 1;
		points.push_back(pint);
	}

	while (l != 1) { 
		cout << "-----" << endl;
		cout << "iteration: " << iter << endl;
		cout << "current_l: " << l << endl;
		iter += 1;
		
		double min_metric = pow(10, 9);
		pair<int, int> min_pair = { -1, 1 };
		for (int j = 0; j < l - 1; j++) {
			cout << j << endl;
			for (int k = j + 1; k < l; k++) {
				pair_dots = make_pair(points[j], points[k]);
				auto it = p_points.find(pair_dots);
				if (it != p_points.end()) {
					metric = it->second;
				}
				else {
					metric = points[j].p(points[k]) - (w * points[j].n * points[k].n);
					if (metric > min_metric) {
						p_points[pair_dots] = metric;

					}
				}
				if (metric < min_metric) {
					min_metric = metric;
					min_pair = make_pair(j, k);
				}
			}
		}
		Fi.push_back(make_pair(min_metric, iter));
		p1 = points[min_pair.first];
		p2 = points[min_pair.second];
		n1 = p1.n;
		n2 = p2.n;
		new_centroid.x = count_centroid(p1.x, p2.x, n1, n2);
		new_centroid.y = count_centroid(p1.y, p2.y, n1, n2);
		new_centroid.n = n1 + n2;
		if (min_pair.first > min_pair.second) {
			points.erase(points.begin() + min_pair.first);
			points.erase(points.begin() + min_pair.second);
		}
		else {
			points.erase(points.begin() + min_pair.second);
			points.erase(points.begin() + min_pair.first);
		}
		points.push_back(new_centroid);
		l = points.size();
	}
	return Fi;



}


vector<long double> readnums(const std::string& filename) {
	std::vector<long double> numbers;
	std::ifstream file(filename);

	if (!file.is_open()) {
		throw std::runtime_error("Не удалось открыть файл");
	}
	copy(std::istream_iterator<long double>(file),
		std::istream_iterator<long double>(),
		std::back_inserter(numbers));

	file.close();
	return numbers;
}


long double return_quadratic(long double y0, long double y1, long double y2, long double y3) {
	y3 -= y0;
	y2 -= y0;
	y1 -= y0;
	return (19 * (y1 * y1) - 11 * (y2 * y2) + 41 * (y3 * y3) + (12 * y1 * y2) -(64 * y1 * y3) - (46 * y2 * y3)) / 245;

}


void visualizePoints(const std::vector<std::pair<int, double>>& points, pair<int, double> elbow = { -1, -1 }, int elbowIndex = -1) {
	//НУЖЕН SFML.
	if (points.empty()) return;

	// Параметры окна
	const int windowWidth = 1200;
	const int windowHeight = 800;
	const int marginLeft = 80;
	const int marginRight = 60;
	const int marginTop = 60;
	const int marginBottom = 80;

	int minX = points[0].first;
	int maxX = points[0].first;
	double minY = points[0].second;
	double maxY = points[0].second;

	for (const auto& point : points) {
		minX = std::min(minX, point.first);
		maxX = std::max(maxX, point.first);
		minY = std::min(minY, point.second);
		maxY = std::max(maxY, point.second);
	}

	double yRange = maxY - minY;
	if (yRange == 0) yRange = 1;
	minY -= yRange * 0.1;
	maxY += yRange * 0.1;

	// Функции преобразования координат
	auto transformX = [&](int x) -> float {
		return marginLeft + (x - minX) * (windowWidth - marginLeft - marginRight) / static_cast<double>(maxX - minX);
	};

	auto transformY = [&](double y) -> float {
		return marginTop + (maxY - y) * (windowHeight - marginTop - marginBottom) / (maxY - minY);
	};

	sf::RenderWindow window(sf::VideoMode(windowWidth, windowHeight), "");

	sf::Font font;
	font.loadFromFile("C:\\Windows\\Fonts\\arial.ttf"); 

	const float pointRadius = 2.0f;
	const float elbowPointRadius = 9.0f;
	const float elbowpointRadius = 6.0f;
	bool hasElbow = (elbowIndex >= 0 && elbowIndex < static_cast<int>(points.size()));
	bool haselbow = (elbow.second != -1);
	while (window.isOpen()) {
		sf::Event event;
		while (window.pollEvent(event)) {
			if (event.type == sf::Event::Closed)
				window.close();
		}

		window.clear(sf::Color::White);

		sf::RectangleShape xAxis(sf::Vector2f(windowWidth - marginLeft - marginRight + 10, 2));
		xAxis.setPosition(marginLeft - 5, transformY(0));
		xAxis.setFillColor(sf::Color::Black);
		window.draw(xAxis);

		sf::RectangleShape yAxis(sf::Vector2f(2, windowHeight - marginTop - marginBottom + 10));
		yAxis.setPosition(marginLeft - 5, marginTop - 5);
		yAxis.setFillColor(sf::Color::Black);
		window.draw(yAxis);
		int xStep = 1;
		double xRangeDisplay = maxX - minX;
		if (xRangeDisplay > 0) {
			double rawStep = xRangeDisplay / 8.0; 
			int power = (int)std::log10(rawStep);
			double magnitude = std::pow(10.0, power);
			double normalized = rawStep / magnitude;

			if (normalized < 1.5) xStep = (int)(1 * magnitude);
			else if (normalized < 3.5) xStep = (int)(2 * magnitude);
			else if (normalized < 7.5) xStep = (int)(5 * magnitude);
			else xStep = (int)(10 * magnitude);

			if (xStep < 1) xStep = 1;
		}

		int firstX = ((int)minX / xStep) * xStep;
		if (firstX < minX) firstX += xStep;

		for (int x = firstX; x <= maxX; x += xStep) {
			float xPos = transformX(x);
			if (xPos >= marginLeft - 10 && xPos <= windowWidth - marginRight + 10) {
	
				sf::RectangleShape gridLine(sf::Vector2f(1, windowHeight - marginTop - marginBottom));
				gridLine.setPosition(xPos, marginTop);
				gridLine.setFillColor(sf::Color(220, 220, 220));
				window.draw(gridLine);

				sf::RectangleShape tick(sf::Vector2f(3, 8));
				tick.setPosition(xPos - 1.5f, transformY(0));
				tick.setFillColor(sf::Color::Black);
				window.draw(tick);

				if (font.loadFromFile("C:\\Windows\\Fonts\\arial.ttf")) {
					sf::Text label;
					label.setFont(font);
					label.setString(std::to_string(x));
					label.setCharacterSize(11);
					label.setFillColor(sf::Color::Black);
					label.setPosition(xPos - 15, transformY(0) + 5);
					window.draw(label);
				}
			}
		}
		double yStep = 1.0;
		double yRangeDisplay = maxY - minY;
		if (yRangeDisplay > 0) {
			double rawStep = yRangeDisplay / 8.0;
			int power = (int)std::log10(rawStep);
			double magnitude = std::pow(10.0, power);
			double normalized = rawStep / magnitude;

			if (normalized < 1.5) yStep = 1 * magnitude;
			else if (normalized < 3.5) yStep = 2 * magnitude;
			else if (normalized < 7.5) yStep = 5 * magnitude;
			else yStep = 10 * magnitude;
		}

		double firstY = std::ceil(minY / yStep) * yStep;

		for (double y = firstY; y <= maxY; y += yStep) {
			float yPos = transformY(y);
			if (yPos >= marginTop - 10 && yPos <= windowHeight - marginBottom + 10) {
		
				sf::RectangleShape gridLine(sf::Vector2f(windowWidth - marginLeft - marginRight, 1));
				gridLine.setPosition(marginLeft, yPos);
				gridLine.setFillColor(sf::Color(220, 220, 220));
				window.draw(gridLine);

				sf::RectangleShape tick(sf::Vector2f(8, 3));
				tick.setPosition(marginLeft - 8, yPos - 1.5f);
				tick.setFillColor(sf::Color::Black);
				window.draw(tick);

				if (font.loadFromFile("C:\\Windows\\Fonts\\arial.ttf")) {
					sf::Text label;
					label.setFont(font);
					label.setString(std::to_string((int)y));
					label.setCharacterSize(11);
					label.setFillColor(sf::Color::Black);
					label.setPosition(marginLeft - 45, yPos - 8);
					window.draw(label);
				}
			}
		}
		sf::VertexArray lines(sf::LineStrip);
		for (const auto& point : points) {
			lines.append(sf::Vertex(sf::Vector2f(transformX(point.first), transformY(point.second)), sf::Color::Blue));
		}
		window.draw(lines);

		for (size_t i = 0; i < points.size(); ++i) {
			sf::CircleShape pointShape(pointRadius);
			pointShape.setPosition(transformX(points[i].first) - pointRadius,
				transformY(points[i].second) - pointRadius);

		    pointShape.setFillColor(sf::Color::Blue);

			window.draw(pointShape);
		}
		if (haselbow) {
			sf::CircleShape pointShape(elbowpointRadius);
			pointShape.setPosition(transformX(elbow.first) - elbowpointRadius,
				transformY(elbow.second) - elbowpointRadius);
			pointShape.setFillColor(sf::Color::Red);
			pointShape.setOutlineThickness(2);
			window.draw(pointShape);
		}


		// Добавляем заголовок
		if (font.loadFromFile("C:\\Windows\\Fonts\\arial.ttf")) {
			sf::Text title;
			title.setFont(font);
			title.setCharacterSize(18);
			title.setFillColor(sf::Color::Black);
			title.setStyle(sf::Text::Bold);
			sf::FloatRect titleRect = title.getLocalBounds();
			title.setPosition(windowWidth / 2 - titleRect.width / 2, 15);
			window.draw(title);
		}

		window.display();
	}
}


int find_elbow3(vector<long double> numbers) {
	int n = numbers.size();
	int bestn = first_method(n);
	cout << "n: " << n << endl;
	cout << "bestn: " << bestn << endl;
	int ratio = bestn - n;
	long double fi, fi1;
	long double k, b, delta, previous_delta;
	vector<long double> ankles, previous_ankles, best_previous_ankles;
	bool found = false;
	best_previous_ankles = {};
	// точки, по которым строим прямую
	fi1 = numbers[n - 1];
	fi = numbers[n - 2];
	k = fi1 - fi;
	b = fi - k * (n - 2);
	cout << "k, b: " << k << " " << b << endl;
	for (int i = 0; i < ratio + 1; i++) {
		numbers.push_back(k * (n + (i / 50)) + b);
	}

	vector<int> factors = factorize(bestn);
	// cur_dots - точки на данной итерации, первая иетрация начинается с первой и последней точки. Все согласно священному Орехову.
	vector<pair<int, double>> cur_dots = {
		make_pair(0, numbers[0]),
		make_pair(bestn, numbers[bestn])
	}; 

	cout << "Initial cur_dots: (0, " << numbers[0] << ") and (" << bestn << ", " << numbers[bestn] << ")" << endl;
	cout << "numbers size: " << numbers.size() << endl;
	previous_ankles = {};

	for (int j = 0; j < factors.size(); j++) {
		int factor = factors[j];
		cout << "\n=== Iteration " << j << ", factor = " << factor << " ===" << endl;

		vector<pair<int, double>> new_dots;

		for (int k = 0; k < (int)cur_dots.size() - 1; k++) {
			int x1 = cur_dots[k].first;
			int x2 = cur_dots[k + 1].first;
			double y1 = cur_dots[k].second;
			double y2 = cur_dots[k + 1].second;


			for (int t = 1; t < factor; t++) {
				int new_x = x1 + (x2 - x1) * t / factor;
				double new_y = numbers[new_x];
				new_dots.push_back(make_pair(new_x, new_y));
			}
		}

		vector<pair<int, double>> result;
		result.insert(result.end(), cur_dots.begin(), cur_dots.end());
		result.insert(result.end(), new_dots.begin(), new_dots.end());

		sort(result.begin(), result.end(),
			[](const auto& a, const auto& b) { return a.first < b.first; });

		cur_dots = result;
		//это отладка. Выводит ординату(ось y) всех точек на данной итерации.
		//for (int j = 0; j < result.size(); j++) {
		//	cout << result[j].second << "!" << endl;
		//}
		cout << "cur_dots size after iteration " << j << ": " << cur_dots.size() << endl;
		cout << "ankles on previous iteration: " << previous_ankles.size() << endl;
		// Поиск локтя
		if (previous_ankles.size() == 1) {
			best_previous_ankles = previous_ankles;
		}
		ankles.clear();
		previous_delta = 1;

		for (int k = 0; k < (int)cur_dots.size() - 3; k++) {
			delta = return_quadratic(cur_dots[k].second,
				cur_dots[k + 1].second,
				cur_dots[k + 2].second,
				cur_dots[k + 3].second);

			if ((previous_delta <= 0) && (delta > 0)) {
				ankles.push_back(cur_dots[k + 2].second);
			}
			previous_delta = delta;
		}
		visualizePoints(cur_dots);
		if ((best_previous_ankles.size() == 1) && (ankles.size() > 1)) {
			for (int i = 0; i < (int)numbers.size(); i++) {
				if (numbers[i] == best_previous_ankles[0]) {
					found = true;
					visualizePoints(cur_dots, make_pair(i, numbers[i]), 1);
					cout << "FOUND ELBOW at index: " << i << endl;
					return i;
				}
			}
			break;
		}

		previous_ankles = ankles;
	}

	return found ? -1 : -1;
}

int find_elbow(vector<long double> numbers) { //ЭТО НЕ ТА ФУНКЦИЯ. РАБОЧАЯ ДЛЯ ПОИСКА ЛОКТЯ - FIND ELBOW3. эта функция оставлена, потому что лично мне понятнее в плане логики
	int n = numbers.size(), x1, x2, it;
	//вычисление оптимального числа с большим колвом делителей
	int bestn = first_method(n);
	int ratio = bestn - n;
	long double fi, fi1;
	long double k, b, delta, previous_delta;
	vector<long double> ankles, previous_ankles;
	bool found = false;
	fi1 = numbers[n - 1];
	fi = numbers[n - 2];
	b = ((fi1 * (n - 2)) - fi) / (n - 3);
	k = (fi - b) / (n - 2);
	vector<pair<int, double>> all_dots;
	cout << bestn << endl;
	//достраивается прямая по двум последним точкам
	for (int i = 0; i < ratio; i++) {
		numbers.push_back(k * (n + i) + b);
	}
	for (int p = 0; p < bestn + 1; p++) {
		all_dots.push_back(make_pair(p, numbers[p]));
	}
	vector<int> factors;
	//итерации
	factors = factorize(bestn);
	vector<pair<int, double>> cur_dots = { make_pair(0, numbers[0]), make_pair(bestn, numbers[bestn]) }, dots_to_push, result;
	pair<int, double> dot1, dot2;
	previous_ankles = {};
	for (int j = 0; j < factors.size(); j++) {
		bestn /= factors[j];
		for (int k = 0; k < cur_dots.size() - 1; k++) {
			dot1 = cur_dots[k];
			dot2 = cur_dots[k + 1];
			x1 = dot1.first;
			x2 = dot2.first;
			//if ((x2 - x1) % factors[j] != 0) {
			//	cout << "ОЙ" << endl;
			//}
			ratio = (x2 - x1) / factors[j];
			it = x1 + ratio;
			//cout << "RATIO" << ratio << endl;
			while (it != x2) {
				it += ratio;
				if (it < numbers.size()) {
					dots_to_push.push_back(make_pair(it, numbers[it]));
				}

			}
			if (it != x2) {
				cout << it << " " <<  x2 << endl;
				//cout << "АХТУНГ";
			}
		}
		merge(cur_dots.begin(), cur_dots.end(),
			dots_to_push.begin(), dots_to_push.end(),
			std::back_inserter(result),
			[](const auto& a, const auto& b) {
			return a.first < b.first;
		});
		cur_dots = result;
		//ищем локоть сравнением квадратичных форм
		previous_delta = 1;
		for (int k = 0; k < cur_dots.size() - 3; k++) {
			delta = return_quadratic(cur_dots[k].second, cur_dots[k + 1].second, cur_dots[k + 2].second, cur_dots[k + 3].second);
			if ((previous_delta <= 0) && (delta > 0)) {
				ankles.push_back(cur_dots[k + 3].second);
			}
			previous_delta = delta;
		}
		if ((previous_ankles.size() == 1) && (ankles.size() > 1)) {
			for (int i = 0; i < numbers.size(); i++) {
				if (numbers[i] == previous_ankles[0]) {
					found = true;
					for (int j = 0; j < result.size(); j++) {
						cout << result[j].first << "!" <<  endl;
					}
					return i;
					break;
				}
			}
			break;
		}
		previous_ankles = ankles;
		
		ankles.clear();
	}
	if (not found) {
		return -1;
	}
}
int second_method(double number, double oneperc_dat = 100) { //аппроксимация через округление
	int approxed_number = 1, least_prime;

	while (number != 1) {
		least_prime = factorize(number, true)[0];
		if (least_prime > 1) {
			approxed_number *= least_prime;
			number /= least_prime;
		}
		else {
			number = round(number / 2);
			approxed_number *= 2;
		}
	
		
	}

	
	return approxed_number;

}

int main() {
	const int LIMIT = 50000;
	setlocale(LC_ALL, "Russian");
	string filename = "numbers_with_many_divisors.csv";
	string features_name = "features.csv";
	vector<pair<double, double>> feats = readfeaturesFromCSV(features_name);
	//закомментированный код ниже тестирует 3 метода аппроксимации.
	//int var1, var2, var3, k1, k2, k3;
	//analyze_numbers(LIMIT, filename);

	//int n;
	//cin >> n;

	//pair<int, std::vector<int>> sl = solution(n);
	//setlocale(LC_ALL, "Russian");
	//for (size_t i = 0; i < sl.second.size(); i++) {
	//	cout << sl.second[i];
	//	if (i != sl.second.size() - 1) {
	//		cout << " * ";
	//	}
	//}
	//cout << endl;
	//cout << "Анализ введенного числа " << n << ":" << endl;
	//var1 = sl.first;
	//k1 = factorize(var1).size();
	//var2 = first_method(n);
	//k2 = factorize(var2).size();
	//var3 = second_method(n);
	//k3 = factorize(var3).size();
	//cout << var1 << " " << var2 << " " << var3 << endl;
	//cout << k1 << " " << k2 << " " << k3 << endl;
	//pair<int, std::vector<int>> sl;
	//int least_divs = 15;
	//49984
	/*vector<pair<int, int>> nums = readNumbersFromCSV(filename);
	for (n = 20000; n < LIMIT; n++) {
		sl = solution(n, nums);
		var1 = sl.first;
		cout << var1;
		k1 = count_prime_divisors(var1);
		var2 = first_method(n);
		
		k2 = count_prime_divisors(var2);
		if (k1 < least_divs) {
			least_divs = k1;
		}
		if (k2 < least_divs) {
			least_divs = k2;
		}
		cout << "---------" << endl;
		cout << n << " n" << endl;
		cout << var1 << endl;
		cout << var2 << endl;
		cout << k1 << endl;
		cout << k2 << endl;

	}
	cout << "least_divs " << least_divs << endl;
	return 0;*/
	//for (int i = 0; i < 10/*feats.size()*/; i++) {
	//	cout << setprecision(11) << feats[i].first << " " << feats[i].second << endl;
	//}
	//vector<pair<double, int>> iters = modified_centroid(feats);
	//for (int i = 0; i < iters.size(); i++) {
	//	cout << "Fi: " << iters[i].first << "iteration: " << iters[i].second << endl;
	//}
	vector<long double> numbers = readnums("ankle.txt");
	int ankle = find_elbow3(numbers);
	cout << numbers[ankle];
}
