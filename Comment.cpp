#include "Comment.h"
#include "JiraSystem.h"

Comment::Comment() : date(std::time(nullptr))
{
}

Comment::Comment(const std::shared_ptr<User>& author, const std::string& description)
{
    setAuthor(author);
    setDescription(description);
    date = std::time(nullptr);
}

std::shared_ptr<User> Comment::getAuthor() const
{
    return author.lock();
}

const std::string& Comment::getDescription() const
{
    return description;
}

std::time_t Comment::getDate() const
{
    return date;
}

void Comment::setAuthor(std::shared_ptr<User> author)
{
    if (!author) {
        throw std::invalid_argument("The author of the comment can't be null.");
    }
    this->author = author;
}

void Comment::setDescription(const std::string& descr)
{
    if (descr.empty()) {
        throw std::invalid_argument("Comment description can't be empty.");
    }
    description = descr;
}

void Comment::save(std::ofstream& out) const
{
    auto sharedAuthor = author.lock();
    if (sharedAuthor) out << sharedAuthor->getName() << "\n";
    else out << "Unknown\n";
    out << description << "\n";
    out << date << "\n";
}

void Comment::load(std::ifstream& in, JiraSystem& system)
{
    std::string tempName;
    std::string tempDate;
    std::getline(in, tempName);
    std::getline(in, description);
    std::getline(in, tempDate);
    date = (std::time_t)std::stoll(tempDate);

    if (tempName != "Unknown" && !tempName.empty()) author = system.getUser(tempName);
    else author.reset();
}
