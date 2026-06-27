#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <map>
#include <cassert>

using namespace std;
vector<string> ReadFileLines(const string& path) {
	vector<string> lines;
	fstream file_handler(path.c_str());

	if (file_handler.fail()) {
		cout << "\n\nERROR: Can't open the file\n\n";
		return lines;
	}
	string line;

	while (getline(file_handler, line)) {
		if (line.empty())
			continue;
		lines.push_back(line);
	}

	file_handler.close();
	return lines;
}

void WriteFileLines(const string& path, const vector<string>& lines, bool append = true) {
	auto status = ios::in | ios::out | ios::app;

	if (!append)
		status = ios::in | ios::out | ios::trunc;	// overwrite

	fstream file_handler(path.c_str(), status);

	if (file_handler.fail()) {
		cout << "\n\nERROR: Can't open the file\n\n";
		return;
	}
	for (const auto& line : lines)
		file_handler << line << "\n";

	file_handler.close();
}

vector<string> SplitString(string s, const string& delimiter = ",") {
	vector<string> strs;
	int pos = 0;
	string substr;
	while ((pos = (int)s.find(delimiter)) != -1) {
		substr = s.substr(0, pos);
		strs.push_back(substr);
		s.erase(0, pos + delimiter.length());
	}
	strs.push_back(s);
	return strs;
}

int ToInt(const string& str) {
	istringstream iss(str);
	int num;
	iss >> num;
	return num;
}

int ReadInt(int low, int high) {
	cout << "\nEnter number in range " << low << " - " << high << ": ";
	int value;
	cin >> value;

	if (low <= value && value <= high)
		return value;

	cout << "ERROR: invalid number...Try again\n";
	return ReadInt(low, high);
}

int ShowReadMenu(const vector<string>& choices) {
	cout << "\nMenu:\n";
	for (int ch = 0; ch < (int)choices.size(); ++ch) {
		cout << "\t" << ch + 1 << ": " << choices[ch] << "\n";
	}
	return ReadInt(1, choices.size());
}

class Question {
private:
	int question_id;
	int parent_question_id;
	int from_user_id;
	int to_user_id;
	int is_anonymous_questions;	// 0 or 1
	string question_text;
	string answer_text;			// empty = not answered

public:
	Question() {
		question_id = parent_question_id = from_user_id = to_user_id = -1;
		is_anonymous_questions = 1;
	}

	Question(const string& line) {
		vector<string> substrs = SplitString(line);
		assert(substrs.size() == 7);

		question_id = ToInt(substrs[0]);
		parent_question_id = ToInt(substrs[1]);
		from_user_id = ToInt(substrs[2]);
		to_user_id = ToInt(substrs[3]);
		is_anonymous_questions = ToInt(substrs[4]);
		question_text = substrs[5];
		answer_text = substrs[6];
	}

	string ToString() const {
		ostringstream oss;
		oss << question_id << "," << parent_question_id << "," << from_user_id << "," << to_user_id << "," << is_anonymous_questions << "," << question_text << "," << answer_text;
		return oss.str();
	}

	void PrintToQuestion() const {
		string prefix = "";
		if (parent_question_id != -1)
			prefix = "\tThread: ";

		cout << prefix << "Question Id (" << question_id << ")";
		if (!is_anonymous_questions)
			cout << " from user id(" << from_user_id << ")";
		cout << "\t Question: " << question_text << "\n";

		if (answer_text != "")
			cout << prefix << "\tAnswer: " << answer_text << "\n";
		cout << "\n";
	}

	void PrintFromQuestion() const {
		cout << "Question Id (" << question_id << ")";
		if (!is_anonymous_questions)
			cout << " !AQ";

		cout << " to user id(" << to_user_id << ")";
		cout << "\t Question: " << question_text;

		if (answer_text != "")
			cout << "\tAnswer: " << answer_text << "\n";
		else
			cout << "\tNOT Answered YET\n";
	}

	void PrintFeedQuestion() const {
		if (parent_question_id != -1)
			cout << "Thread Parent Question ID (" << parent_question_id << ") ";

		cout << "Question Id (" << question_id << ")";
		if (!is_anonymous_questions)
			cout << " from user id(" << from_user_id << ")";

		cout << " To user id(" << to_user_id << ")";

		cout << "\t Question: " << question_text << "\n";
		if (answer_text != "")
			cout << "\tAnswer: " << answer_text << "\n";
	}

    // --- Getters & Setters ---
    int GetQuestionId() const { return question_id; }
    int GetParentQuestionId() const { return parent_question_id; }
    int GetFromUserId() const { return from_user_id; }
    int GetToUserId() const { return to_user_id; }
    string GetAnswerText() const { return answer_text; }
    void SetAnswerText(const string& text) { answer_text = text; }

    void SetNewQuestion(int id, int parent, int from, int to, int is_anon, const string& text) {
        question_id = id;
        parent_question_id = parent;
        from_user_id = from;
        to_user_id = to;
        is_anonymous_questions = is_anon;
        question_text = text;
    }
};

class User {
private:
	int user_id;		// internal system ID
	string user_name;
	string password;
	string name;
	string email;
	int allow_anonymous_questions;	// 0 or 1

	vector<int> questions_id_from_me;
	map<int, vector<int>> questionid_questionidsThead_to_map;

public:
	User() {
		user_id = allow_anonymous_questions = -1;
	}

	User(const string& line) {
		vector<string> substrs = SplitString(line);
		assert(substrs.size() == 6);

		user_id = ToInt(substrs[0]);
		user_name = substrs[1];
		password = substrs[2];
		name = substrs[3];
		email = substrs[4];
		allow_anonymous_questions = ToInt(substrs[5]);
	}

	string ToString() const {
		ostringstream oss;
		oss << user_id << "," << user_name << "," << password << "," << name << "," << email << "," << allow_anonymous_questions;
		return oss.str();
	}

	void Print() const {
		cout << "User " << user_id << ", " << user_name << " " << password << ", " << name << ", " << email << "\n";
	}

    int GetUserId() const { return user_id; }
    string GetUserName() const { return user_name; }
    string GetName() const { return name; }
    int GetAllowAnonymous() const { return allow_anonymous_questions; }
    bool CheckPassword(const string& pass) const { return password == pass; }

    const vector<int>& GetQuestionsFromMe() const { return questions_id_from_me; }
    const map<int, vector<int>>& GetQuestionsToMe() const { return questionid_questionidsThead_to_map; }

    void ResetQuestions() {
        questions_id_from_me.clear();
        questionid_questionidsThead_to_map.clear();
    }

    void AddQuestionFromMe(int q_id) {
        questions_id_from_me.push_back(q_id);
    }

    void AddQuestionToMeThread(int thread_id, int q_id) {
        questionid_questionidsThead_to_map[thread_id].push_back(q_id);
    }

    void SetNewUser(int id, const string& uname, const string& pass, const string& nm, const string& em, int anon) {
        user_id = id;
        user_name = uname;
        password = pass;
        name = nm;
        email = em;
        allow_anonymous_questions = anon;
    }
};

class QuestionsManager {
private:
	map<int, vector<int>> questionid_questionidsThead_to_map;
	map<int, Question> questionid_questionobject_map;
	int last_id;

    // Helper made private as it's only used internally
    int ReadQuestionIdAny(const User& user) {
		int question_id;
		cout << "Enter Question id or -1 to cancel: ";
		cin >> question_id;

		if (question_id == -1)
			return -1;

		if (!questionid_questionobject_map.count(question_id)) {
			cout << "\nERROR: No question with such ID. Try again\n\n";
			return ReadQuestionIdAny(user);
		}
		Question& question = questionid_questionobject_map[question_id];

		if (question.GetToUserId() != user.GetUserId()) {
			cout << "\nERROR: Invalid question ID. Try again\n\n";
			return ReadQuestionIdAny(user);
		}
		return question_id;
	}

    int ReadQuestionIdThread(const User& user) {
		int question_id;
		cout << "For thread question: Enter Question id or -1 for new question: ";
		cin >> question_id;

		if (question_id == -1)
			return -1;

		if (!questionid_questionidsThead_to_map.count(question_id)) {
			cout << "No thread question with such ID. Try again\n";
			return ReadQuestionIdThread(user);
		}
		return question_id;
	}

public:
	QuestionsManager() {
		last_id = 0;
	}

	void LoadDatabase() {
		last_id = 0;
		questionid_questionidsThead_to_map.clear();
		questionid_questionobject_map.clear();

		vector<string> lines = ReadFileLines("18_questions.txt");
		for (const auto& line : lines) {
			Question question(line);
			last_id = max(last_id, question.GetQuestionId());

			questionid_questionobject_map[question.GetQuestionId()] = question;

			if (question.GetParentQuestionId() == -1)
				questionid_questionidsThead_to_map[question.GetQuestionId()].push_back(question.GetQuestionId());
			else
				questionid_questionidsThead_to_map[question.GetParentQuestionId()].push_back(question.GetQuestionId());
		}
	}

	void FillUserQuestions(User& user) const {
		user.ResetQuestions();

		for (const auto& pair : questionid_questionidsThead_to_map) {
			for (const auto& question_id : pair.second) {
				const Question& question = questionid_questionobject_map.at(question_id);

				if (question.GetFromUserId() == user.GetUserId())
					user.AddQuestionFromMe(question.GetQuestionId());

				if (question.GetToUserId() == user.GetUserId()) {
					if (question.GetParentQuestionId() == -1)
						user.AddQuestionToMeThread(question.GetQuestionId(), question.GetQuestionId());
					else
						user.AddQuestionToMeThread(question.GetParentQuestionId(), question.GetQuestionId());
				}
			}
		}
	}

	void PrintUserToQuestions(const User& user) const {
		cout << "\n";
        auto user_map = user.GetQuestionsToMe();

		if (user_map.size() == 0)
			cout << "No Questions";

		for (const auto& pair : user_map) {
			for (const auto& question_id : pair.second) {
				const Question& question = questionid_questionobject_map.at(question_id);
				question.PrintToQuestion();
			}
		}
		cout << "\n";
	}

	void PrintUserFromQuestions(const User& user) const {
		cout << "\n";
        auto user_vec = user.GetQuestionsFromMe();

		if (user_vec.size() == 0)
			cout << "No Questions";

		for (const auto& question_id : user_vec) {
			const Question& question = questionid_questionobject_map.at(question_id);
			question.PrintFromQuestion();
		}
		cout << "\n";
	}

	void AnswerQuestion(const User& user) {
		int question_id = ReadQuestionIdAny(user);

		if (question_id == -1)
			return;

		Question& question = questionid_questionobject_map[question_id];
		question.PrintToQuestion();

		if (question.GetAnswerText() != "")
			cout << "\nWarning: Already answered. Answer will be updated\n";

		cout << "Enter answer: ";
		string answer;
		getline(cin, answer);
		getline(cin, answer);
        question.SetAnswerText(answer);
	}

	void DeleteQuestion(const User& user) {
		int question_id = ReadQuestionIdAny(user);

		if (question_id == -1)
			return;

		vector<int> ids_to_remove;

		if (questionid_questionidsThead_to_map.count(question_id)) {
			ids_to_remove = questionid_questionidsThead_to_map[question_id];
			questionid_questionidsThead_to_map.erase(question_id);
		} else {
			ids_to_remove.push_back(question_id);

			for (auto& pair : questionid_questionidsThead_to_map) {
				vector<int>& vec = pair.second;
				for (int pos = 0; pos < (int)vec.size(); ++pos) {
					if (question_id == vec[pos]) {
						vec.erase(vec.begin() + pos);
						break;
					}
				}
			}
		}

		for (auto id : ids_to_remove) {
			questionid_questionobject_map.erase(id);
		}
	}

	void AskQuestion(const User& user, pair<int, int> to_user_pair) {
		int is_anon;

		if (!to_user_pair.second) {
			cout << "Note: Anonymous questions are not allowed for this user\n";
			is_anon = 0;
		} else {
			cout << "Is anonymous questions?: (0 or 1): ";
			cin >> is_anon;
		}

		int parent_id = ReadQuestionIdThread(user);

		cout << "Enter question text: ";
        string text;
		getline(cin, text);
		getline(cin, text);

        Question question;
        question.SetNewQuestion(++last_id, parent_id, user.GetUserId(), to_user_pair.first, is_anon, text);

		questionid_questionobject_map[question.GetQuestionId()] = question;

		if (question.GetParentQuestionId() == -1)
			questionid_questionidsThead_to_map[question.GetQuestionId()].push_back(question.GetQuestionId());
		else
			questionid_questionidsThead_to_map[question.GetParentQuestionId()].push_back(question.GetQuestionId());
	}

	void ListFeed() const {
		for (const auto& pair : questionid_questionobject_map) {
			const Question& question = pair.second;

			if (question.GetAnswerText() == "")
				continue;

			question.PrintFeedQuestion();
		}
	}

	void UpdateDatabase() const {
		vector<string> lines;

		for (const auto& pair : questionid_questionobject_map)
			lines.push_back(pair.second.ToString());

		WriteFileLines("18_questions.txt", lines, false);
	}
};

class UsersManager {
private:
	map<string, User> userame_userobject_map;
	User current_user;
	int last_id;

public:
	UsersManager() {
		last_id = 0;
	}

	void LoadDatabase() {
		last_id = 0;
		userame_userobject_map.clear();

		vector<string> lines = ReadFileLines("18_users.txt");
		for (const auto& line : lines) {
			User user(line);
			userame_userobject_map[user.GetUserName()] = user;
			last_id = max(last_id, user.GetUserId());
		}
	}

	void AccessSystem() {
		int choice = ShowReadMenu( { "Login", "Sign Up" });
		if (choice == 1)
			DoLogin();
		else
			DoSignUp();
	}

	void DoLogin() {
		LoadDatabase();

		while (true) {
            string uname, pass;
			cout << "Enter user name & password: ";
			cin >> uname >> pass;

			if (!userame_userobject_map.count(uname)) {
				cout << "\nInvalid user name or password. Try again\n\n";
				continue;
			}
			User user_exist = userame_userobject_map[uname];

			if (!user_exist.CheckPassword(pass)) {
				cout << "\nInvalid user name or password. Try again\n\n";
				continue;
			}
			current_user = user_exist;
			break;
		}
	}

	void DoSignUp() {
        string uname, pass, name, email;
        int anon;

		while (true) {
			cout << "Enter user name. (No spaces): ";
			cin >> uname;

			if (userame_userobject_map.count(uname))
				cout << "Already used. Try again\n";
			else
				break;
		}
		cout << "Enter password: "; cin >> pass;
		cout << "Enter name: "; cin >> name;
		cout << "Enter email: "; cin >> email;
		cout << "Allow anonymous questions? (0 or 1): "; cin >> anon;

        current_user.SetNewUser(++last_id, uname, pass, name, email, anon);
		userame_userobject_map[current_user.GetUserName()] = current_user;

		UpdateDatabase(current_user);
	}

	void ListUsersNamesIds() const {
		for (const auto& pair : userame_userobject_map)
			cout << "ID: " << pair.second.GetUserId() << "\t\tName: " << pair.second.GetName() << "\n";
	}

	pair<int, int> ReadUserId() const {
		int user_id;
		cout << "Enter User id or -1 to cancel: ";
		cin >> user_id;

		if (user_id == -1)
			return make_pair(-1, -1);

		for (const auto& pair : userame_userobject_map) {
			if (pair.second.GetUserId() == user_id)
				return make_pair(user_id, pair.second.GetAllowAnonymous());
		}

		cout << "Invalid User ID. Try again\n";
		return ReadUserId();
	}

	void UpdateDatabase(const User& user) const {
		string line = user.ToString();
		vector<string> lines(1, line);
		WriteFileLines("18_users.txt", lines);
	}

    // Pass by reference so AskMeSystem can update it
    User& GetCurrentUser() { return current_user; }
};

class AskMeSystem {
private:
	UsersManager users_manager;
	QuestionsManager questions_manager;

public:
	void LoadDatabase(bool fill_user_questions = false) {
		users_manager.LoadDatabase();
		questions_manager.LoadDatabase();

		if (fill_user_questions)
			questions_manager.FillUserQuestions(users_manager.GetCurrentUser());
	}

	void run() {
		LoadDatabase();
		users_manager.AccessSystem();
		questions_manager.FillUserQuestions(users_manager.GetCurrentUser());

		vector<string> menu;
		menu.push_back("Print Questions To Me");
		menu.push_back("Print Questions From Me");
		menu.push_back("Answer Question");
		menu.push_back("Delete Question");
		menu.push_back("Ask Question");
		menu.push_back("List System Users");
		menu.push_back("Feed");
		menu.push_back("Logout");

		while (true) {
			int choice = ShowReadMenu(menu);
			LoadDatabase(true);

			if (choice == 1)
				questions_manager.PrintUserToQuestions(users_manager.GetCurrentUser());
			else if (choice == 2)
				questions_manager.PrintUserFromQuestions(users_manager.GetCurrentUser());
			else if (choice == 3) {
				questions_manager.AnswerQuestion(users_manager.GetCurrentUser());
				questions_manager.UpdateDatabase();
			} else if (choice == 4) {
				questions_manager.DeleteQuestion(users_manager.GetCurrentUser());
				questions_manager.FillUserQuestions(users_manager.GetCurrentUser());
				questions_manager.UpdateDatabase();
			} else if (choice == 5) {
				pair<int, int> to_user_pair = users_manager.ReadUserId();
				if (to_user_pair.first != -1) {
					questions_manager.AskQuestion(users_manager.GetCurrentUser(), to_user_pair);
					questions_manager.UpdateDatabase();
				}
			} else if (choice == 6)
				users_manager.ListUsersNamesIds();
			else if (choice == 7)
				questions_manager.ListFeed();
			else
				break;
		}
		run();
	}
};

int main() {
	AskMeSystem service;
	service.run();

	return 0;
}