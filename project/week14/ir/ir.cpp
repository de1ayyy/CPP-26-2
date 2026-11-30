#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>
#include <stdexcept>
#include <iomanip>
#include <cctype>
using namespace std;

// =====================================================================
// [추가 기능 2] 전처리 방식 (문자열 전체 소문자화 여부)
// =====================================================================
enum Preprocess {
    PRE_ORIGINAL = 1,  // 원문 그대로 (대소문자 구분)
    PRE_LOWERCASE = 2  // 전체 소문자화
};

// [추가 기능 1] Vector 표현 방식
enum VectorType {
    VEC_COUNT = 1,     // Simple Term Frequency Vector (Count-vector, 기본 수업 코드)
    VEC_BINARY = 2,    // Binary Vector (있으면 1, 없으면 0)
    VEC_SMOOTH_TF = 3, // Smoothing TF Vector (Laplace: (count + 1) / (총 단어 수 + 단어장 크기))
    VEC_TFIDF = 4      // TF-IDF Vector (TF = count / 총 단어 수, IDF = log10(N / df))
};

const int VEC_COMPARE_ALL = 5; // 4가지 표현 방식 결과를 한 번에 비교

// 문자열 전체를 소문자로 바꾸는 함수
string toLowerString(string text) {
    for (char& c : text)
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return text;
}

// 3. 문장을 단어로 나누기 (Tokenization) - 수업 코드 + 전처리 옵션
vector<string> tokenize(string text, int preprocess = PRE_ORIGINAL) {
    if (preprocess == PRE_LOWERCASE)
        text = toLowerString(text);

    vector<string> words;
    string word = "";

    for (char c : text) {
        if (c == ' ' || c == '\n' || c == '\t' || c == '\r') {
            if (word != "") {
                words.push_back(word);
                word = "";
            }
        }
        else {
            word += c;
        }
    }

    if (word != "")
        words.push_back(word);

    return words;
}

// 2. Document 클래스 정의하기 - 파일을 읽어서 하나의 Document 객체로 저장
class Document {
public:
    string filename;
    string text;             // 원문 전체 (전처리 방식을 바꿔서 다시 토큰화할 수 있도록 보관)
    vector<string> words;
    vector<double> tfVector;
    double similarity;

    Document(string filename) {
        this->filename = filename;
        similarity = 0.0;
    }

    void load(int preprocess = PRE_ORIGINAL) {
        ifstream file(filename);

        if (!file)
            throw runtime_error("파일을 열 수 없습니다: " + filename);

        text = "";
        string line;

        while (getline(file, line))
            text += line + " ";

        words = tokenize(text, preprocess);
        file.close();
    }
};

// vocabulary 안에서 word의 위치(index)를 찾는 함수, 없으면 -1
int findWord(const vector<string>& vocabulary, const string& word) {
    for (size_t i = 0; i < vocabulary.size(); i++) {
        if (vocabulary[i] == word)
            return static_cast<int>(i);
    }
    return -1;
}

// 벡터를 [ a b c ] 형태로 출력하는 함수
void printVector(const vector<double>& v) {
    cout << "[ ";
    for (double x : v)
        cout << x << " ";
    cout << "]" << endl;
}

// 4. Vocabulary 만들기 - 모든 문서에서 등장한 단어를 중복 없이 모은 목록
vector<string> buildVocabulary(const vector<Document>& documents) {
    vector<string> vocabulary;

    for (const Document& doc : documents) {
        for (string word : doc.words) {
            if (findWord(vocabulary, word) == -1)
                vocabulary.push_back(word);
        }
    }

    return vocabulary;
}

// 5. 문서를 TF-vector로 만들기 (Count-vector, 수업 코드)
vector<double> makeTFVector(const vector<string>& words, const vector<string>& vocabulary) {
    vector<double> tf(vocabulary.size(), 0.0);

    for (string word : words) {
        int index = findWord(vocabulary, word);
        if (index != -1)
            tf[index]++;
    }
    return tf;
}

// [추가] Binary Vector: 단어가 있으면 1, 없으면 0
vector<double> makeBinaryVector(const vector<string>& words, const vector<string>& vocabulary) {
    vector<double> v = makeTFVector(words, vocabulary);
    for (double& x : v)
        x = (x > 0) ? 1.0 : 0.0;
    return v;
}

// [추가] Smoothing TF Vector (Laplace / add-one smoothing)
// TF = (단어 출현 횟수 + 1) / (문서 내 총 단어 수 + 단어장 크기)
// -> 한 번도 안 나온 단어도 0이 아닌 작은 값을 가지며, 문서 길이로 나누어 긴 문서의 값이 커지는 문제를 줄임
vector<double> makeSmoothingTFVector(const vector<string>& words, const vector<string>& vocabulary) {
    vector<double> v = makeTFVector(words, vocabulary);
    double denominator = static_cast<double>(words.size() + vocabulary.size());
    if (denominator == 0)
        return v;
    for (double& x : v)
        x = (x + 1.0) / denominator;
    return v;
}

// [추가] IDF 계산: IDF = log10(총 문서 수 / 해당 단어가 나온 문서 수)
// 모든 문서에 나오는 단어는 IDF = 0 이 되어 중요도가 사라짐
vector<double> computeIDF(const vector<Document>& documents, const vector<string>& vocabulary) {
    vector<double> idf(vocabulary.size(), 0.0);
    double N = static_cast<double>(documents.size());

    for (size_t i = 0; i < vocabulary.size(); i++) {
        int df = 0;
        for (const Document& doc : documents) {
            if (findWord(doc.words, vocabulary[i]) != -1)
                df++;
        }
        if (df > 0)
            idf[i] = log10(N / df);
    }
    return idf;
}

// [추가] TF-IDF Vector: TF(= 출현 횟수 / 총 단어 수) x IDF
vector<double> makeTFIDFVector(const vector<string>& words, const vector<string>& vocabulary,
                               const vector<double>& idf) {
    vector<double> v = makeTFVector(words, vocabulary);
    if (words.empty())
        return v;
    for (size_t i = 0; i < v.size(); i++)
        v[i] = (v[i] / words.size()) * idf[i];
    return v;
}

// 선택된 표현 방식에 맞게 벡터를 만들어 주는 함수
vector<double> makeVector(int type, const vector<string>& words, const vector<string>& vocabulary,
                          const vector<double>& idf) {
    switch (type) {
    case VEC_COUNT:     return makeTFVector(words, vocabulary);
    case VEC_BINARY:    return makeBinaryVector(words, vocabulary);
    case VEC_SMOOTH_TF: return makeSmoothingTFVector(words, vocabulary);
    case VEC_TFIDF:     return makeTFIDFVector(words, vocabulary, idf);
    }
    throw invalid_argument("알 수 없는 벡터 표현 방식입니다.");
}

string vectorTypeName(int type) {
    switch (type) {
    case VEC_COUNT:     return "Count(TF)";
    case VEC_BINARY:    return "Binary";
    case VEC_SMOOTH_TF: return "Smoothing TF";
    case VEC_TFIDF:     return "TF-IDF";
    }
    return "?";
}

// 6. 유사도 계산하기 - Cosine Similarity
double cosineSimilarity(const vector<double>& a, const vector<double>& b) {
    if (a.size() != b.size())
        throw invalid_argument("두 벡터의 길이가 다릅니다.");

    double dot = 0.0;
    double normA = 0.0;
    double normB = 0.0;

    for (size_t i = 0; i < a.size(); i++) {
        dot += a[i] * b[i];
        normA += a[i] * a[i];
        normB += b[i] * b[i];
    }

    if (normA == 0 || normB == 0)
        return 0.0;

    return dot / (sqrt(normA) * sqrt(normB));
}

// 메뉴 번호를 입력받는 함수 (숫자가 아니거나 범위를 벗어나면 다시 입력)
int askMenu(const string& prompt, int minValue, int maxValue) {
    while (true) {
        cout << prompt;
        string input;
        if (!getline(cin, input))
            throw runtime_error("입력이 종료되었습니다.");
        try {
            size_t pos = 0;
            int value = stoi(input, &pos);
            if (pos != input.size() || value < minValue || value > maxValue)
                throw out_of_range("범위");
            return value;
        }
        catch (const exception&) {
            cout << minValue << " ~ " << maxValue << " 사이의 숫자를 입력하세요." << endl;
        }
    }
}

// 유사도 순서대로 문서 순번(index)을 정렬해서 반환 (선택 정렬, 같으면 원래 순서 유지)
vector<int> rankDocuments(const vector<Document>& documents) {
    vector<int> order;
    for (size_t i = 0; i < documents.size(); i++)
        order.push_back(static_cast<int>(i));

    for (size_t i = 0; i < order.size(); i++) {
        size_t best = i;
        for (size_t j = i + 1; j < order.size(); j++) {
            if (documents[order[j]].similarity > documents[order[best]].similarity)
                best = j;
        }
        // 같은 유사도일 때 원래 순서가 유지되도록 best를 앞으로 당겨 넣음
        int picked = order[best];
        order.erase(order.begin() + best);
        order.insert(order.begin() + i, picked);
    }
    return order;
}

// [추가 기능 1-5] 4가지 표현 방식의 결과를 표로 비교
void compareAllVectorTypes(vector<Document>& documents, const vector<string>& queryWords,
                           const vector<string>& vocabulary, const vector<double>& idf) {
    cout << endl;
    cout << "[Vector 표현 방식별 유사도 비교]" << endl;
    cout << left << setw(12) << "문서";
    for (int type = VEC_COUNT; type <= VEC_TFIDF; type++)
        cout << setw(15) << vectorTypeName(type);
    cout << endl;

    vector<vector<double>> table(documents.size());
    for (int type = VEC_COUNT; type <= VEC_TFIDF; type++) {
        vector<double> q = makeVector(type, queryWords, vocabulary, idf);
        for (size_t d = 0; d < documents.size(); d++) {
            vector<double> dv = makeVector(type, documents[d].words, vocabulary, idf);
            table[d].push_back(cosineSimilarity(q, dv));
        }
    }

    cout << fixed << setprecision(5);
    for (size_t d = 0; d < documents.size(); d++) {
        cout << setw(10) << documents[d].filename;
        for (double s : table[d])
            cout << setw(15) << s;
        cout << endl;
    }

    cout << setw(10) << "Best";
    for (size_t t = 0; t < 4; t++) {
        size_t best = 0;
        for (size_t d = 1; d < documents.size(); d++)
            if (table[d][t] > table[best][t])
                best = d;
        cout << setw(15) << documents[best].filename;
    }
    cout << endl;
    cout.unsetf(ios::fixed);
    cout << setprecision(6) << right;
}

// 1. IR 시스템 main 함수
int main() {
    try {
        cout << "=== Simple IR Search System ===" << endl;

        // [추가 기능 2] 전처리 방식 선택
        int preprocess = askMenu(
            "전처리 방식을 선택하세요 (1: 원문 그대로, 2: 전체 소문자화): ", 1, 2);
        // [추가 기능 1] 벡터 표현 방식 선택
        int vectorType = askMenu(
            "벡터 표현 방식을 선택하세요 (1: Count(TF), 2: Binary, 3: Smoothing TF, 4: TF-IDF, 5: 전체 비교): ",
            1, 5);

        vector<Document> documents;

        documents.push_back(Document("doc1.txt"));
        documents.push_back(Document("doc2.txt"));
        documents.push_back(Document("doc3.txt"));
        documents.push_back(Document("doc4.txt"));

        for (Document& doc : documents)
            doc.load(preprocess);

        vector<string> vocabulary = buildVocabulary(documents);

        cout << endl;
        cout << "Vocabulary (" << vocabulary.size() << "개)" << endl;
        cout << "[ ";
        for (string word : vocabulary)
            cout << word << " ";
        cout << "]" << endl;

        // TF-IDF에 필요한 IDF는 문서 집합 기준으로 한 번만 계산
        vector<double> idf = computeIDF(documents, vocabulary);

        // 전체 비교(5)일 때는 문서 벡터를 기본 Count(TF)로 보여 줌
        int shownType = (vectorType == VEC_COMPARE_ALL) ? VEC_COUNT : vectorType;

        for (Document& doc : documents)
            doc.tfVector = makeVector(shownType, doc.words, vocabulary, idf);

        cout << endl;
        cout << "Document " << vectorTypeName(shownType) << " Vectors" << endl;

        for (Document& doc : documents) {
            cout << doc.filename << " ";
            printVector(doc.tfVector);
        }

        cout << endl;
        cout << "검색어를 입력하세요: ";

        string query;
        getline(cin, query);

        vector<string> queryWords = tokenize(query, preprocess);
        if (queryWords.empty())
            throw invalid_argument("검색어가 비어 있습니다.");

        vector<double> queryVector = makeVector(shownType, queryWords, vocabulary, idf);

        cout << "Query " << vectorTypeName(shownType) << " Vector ";
        printVector(queryVector);

        cout << endl;
        cout << "Search Result" << endl;

        for (Document& doc : documents) {
            doc.similarity = cosineSimilarity(queryVector, doc.tfVector);

            cout << doc.filename << " : " << doc.similarity << endl;
        }

        int bestIndex = 0;

        for (size_t i = 1; i < documents.size(); i++) {
            if (documents[i].similarity >
                documents[bestIndex].similarity)
                bestIndex = static_cast<int>(i);
        }

        // 유사도 순서대로 정렬한 검색 결과 (실습 목표 5)
        cout << endl;
        cout << "[Search Results (유사도 순)]" << endl;
        vector<int> order = rankDocuments(documents);
        cout << fixed << setprecision(3);
        for (size_t r = 0; r < order.size(); r++) {
            const Document& doc = documents[order[r]];
            cout << r + 1 << ". " << doc.filename << "  similarity: " << doc.similarity << endl;
        }
        cout.unsetf(ios::fixed);
        cout << setprecision(6);

        cout << endl;
        cout << "가장 유사한 문서: " << documents[bestIndex].filename << endl;
        cout << "유사도: " << documents[bestIndex].similarity << endl;

        // [추가 기능 1] 5번 선택 시 4가지 표현 방식 결과를 한 번에 비교
        if (vectorType == VEC_COMPARE_ALL)
            compareAllVectorTypes(documents, queryWords, vocabulary, idf);
    }
    catch (const exception& e) {
        cerr << "오류: " << e.what() << endl;
        return 1;
    }

    return 0;
}
