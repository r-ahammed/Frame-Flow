#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace frameflow::core {

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void Execute() = 0;
    virtual void Undo() = 0;
    virtual std::string GetName() const = 0;
};

class LambdaCommand final : public ICommand {
public:
    LambdaCommand(std::string name, std::function<void()> doFn, std::function<void()> undoFn)
        : name_(std::move(name)), doFn_(std::move(doFn)), undoFn_(std::move(undoFn)) {}

    void Execute() override {
        if (doFn_) doFn_();
    }
    void Undo() override {
        if (undoFn_) undoFn_();
    }
    std::string GetName() const override { return name_; }

private:
    std::string name_;
    std::function<void()> doFn_;
    std::function<void()> undoFn_;
};

/**
 * @brief Bounded RAII Undo/Redo command history stack.
 */
class CommandHistory {
public:
    explicit CommandHistory(size_t maxHistory = 100) : maxHistory_(maxHistory) {}

    void Execute(std::unique_ptr<ICommand> command);
    bool Undo();
    bool Redo();
    void Clear();

    bool CanUndo() const { return cursor_ > 0; }
    bool CanRedo() const { return cursor_ < history_.size(); }
    size_t GetHistorySize() const { return history_.size(); }

    std::string GetUndoName() const;
    std::string GetRedoName() const;

private:
    std::vector<std::unique_ptr<ICommand>> history_;
    size_t cursor_ = 0;
    size_t maxHistory_ = 100;
};

}  // namespace frameflow::core
