#include <iostream>
#include <vector>
#include <string>

// PotionRecipe 클래스

// 포션과 그 재료들을 potionrecipe객체로 묶고, vector를 써서 실행 중 배열을 늘릴 수 있도록 하고 있다.
// SOLID 원칙 관점에선 alchemyworkshop이 모든걸 혼자 하고 있고, 상속없이 레시피를 다루고 있어 본문을 수정해야 다른 기능을 넣을 수 있다. 한마디로 alchemyworkshop에게 모든걸 맡긴 탓에 사소한 일도 alchemyworkshop이 다 해야한다.
class PotionRecipe {
public:
    std::string potionName;
    std::vector<std::string> ingredients;

    PotionRecipe(const std::string& name, const std::vector<std::string>& ingredients)
        : potionName(name), ingredients(ingredients) {
    }
};

// AlchemyWorkshop 클래스
class AlchemyWorkshop {
private:
    std::vector<PotionRecipe> recipes;

public:
    void addRecipe(const std::string& name, const std::vector<std::string>& ingredients) {
        recipes.push_back(PotionRecipe(name, ingredients));
        std::cout << ">> 새로운 레시피 '" << name << "'이(가) 추가되었습니다." << std::endl;
    }

    void displayAllRecipes() const {
        if (recipes.empty()) {
            std::cout << "아직 등록된 레시피가 없습니다." << std::endl;
            return;
        }

        std::cout << "\n--- [ 전체 레시피 목록 ] ---" << std::endl;
        for (const auto& recipe : recipes) {
            std::cout << "- 물약 이름: " << recipe.potionName << std::endl;
            std::cout << "  > 필요 재료: ";
            for (size_t j = 0; j < recipe.ingredients.size(); ++j) {
                std::cout << recipe.ingredients[j] << (j < recipe.ingredients.size() - 1 ? ", " : "");
            }
            std::cout << std::endl;
        }
        std::cout << "---------------------------\n";
    }

    // [추가 기능 1] 물약 이름으로 검색
    void searchByName(const std::string& name) const {
        bool found = false;
        for (const auto& recipe : recipes) {
            if (recipe.potionName == name) {
                std::cout << ">> [검색 결과] " << recipe.potionName << "을(를) 찾았습니다!" << std::endl;
                found = true;
                break;
            }
        }
        if (!found) std::cout << ">> 해당 이름의 물약이 없습니다." << std::endl;
    }

    // [추가 기능 2] 특정 재료가 포함된 레시피 검색
    void searchByIngredient(const std::string& ingredient) const {
        bool found = false;
        std::cout << "\n>> '" << ingredient << "' 재료가 들어가는 레시피 목록:" << std::endl;
        for (const auto& recipe : recipes) {
            for (const auto& ing : recipe.ingredients) {
                if (ing == ingredient) {
                    std::cout << "- " << recipe.potionName << std::endl;
                    found = true;
                    break;
                }
            }
        }
        if (!found) std::cout << ">> 해당 재료를 사용하는 레시피가 없습니다." << std::endl;
    }
};

int main() {
    AlchemyWorkshop myWorkshop;

    while (true) {
        std::cout << "\n⚗️ 연금술 공방 관리 시스템" << std::endl;
        std::cout << "1. 레시피 추가" << std::endl;
        std::cout << "2. 모든 레시피 출력" << std::endl;
        std::cout << "3. 물약 이름으로 검색" << std::endl; // 메뉴 추가
        std::cout << "4. 재료로 검색" << std::endl;      // 메뉴 추가
        std::cout << "5. 종료" << std::endl;
        std::cout << "선택: ";

        int choice;
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cout << "잘못된 입력입니다." << std::endl;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 1) {
            std::string name;
            std::cout << "물약 이름: ";
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, name);

            std::vector<std::string> ingredients_input;
            std::string ingredient;
            std::cout << "재료 입력 (완료 시 '끝' 입력):" << std::endl;
            while (true) {
                std::cout << "재료: ";
                std::getline(std::cin, ingredient);
                if (ingredient == "끝") break;
                ingredients_input.push_back(ingredient);
            }

            if (!ingredients_input.empty()) myWorkshop.addRecipe(name, ingredients_input);
            else std::cout << ">> 추가 취소." << std::endl;

        }
        else if (choice == 2) {
            myWorkshop.displayAllRecipes();

        }
        else if (choice == 3) { // 이름 검색 실행
            std::string searchName;
            std::cout << "검색할 물약 이름: ";
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, searchName);
            myWorkshop.searchByName(searchName);

        }
        else if (choice == 4) { // 재료 검색 실행
            std::string searchIng;
            std::cout << "검색할 재료 이름: ";
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, searchIng);
            myWorkshop.searchByIngredient(searchIng);

        }
        else if (choice == 5) {
            std::cout << "공방 문을 닫습니다..." << std::endl;
            break;
        }
        else {
            std::cout << "잘못된 선택입니다." << std::endl;
        }
    }
    return 0;
}
