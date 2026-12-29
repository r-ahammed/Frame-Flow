#include "Core/CommandHistory.hpp"

namespace frameflow::core {

void CommandHistory::Execute(std::unique_ptr<ICommand> command) {
    if (!command) {
        return;
    }

    if (cursor_ < history_.size()) {
        history_.erase(history_.begin() + static_cast<std::ptrdiff_t>(cursor_), history_.end());
    }

    command->Execute();
    history_.push_back(std::move(command));
    cursor_ = history_.size();

    if (history_.size() > maxHistory_) {
        const size_t excess = history_.size() - maxHistory_;
        history_.erase(history_.begin(), history_.begin() + static_cast<std::ptrdiff_t>(excess));
        cursor_ = history_.size();
    }
}

bool CommandHistory::Undo() {
    if (!CanUndo()) {
        return false;
    }
    --cursor_;
    history_[cursor_]->Undo();
    return true;
}

bool CommandHistory::Redo() {
    if (!CanRedo()) {
        return false;
    }
    history_[cursor_]->Execute();
    ++cursor_;
    return true;
}

void CommandHistory::Clear() {
    history_.clear();
    cursor_ = 0;
}

std::string CommandHistory::GetUndoName() const {
    return CanUndo() ? history_[cursor_ - 1]->GetName() : "";
}

std::string CommandHistory::GetRedoName() const {
    return CanRedo() ? history_[cursor_]->GetName() : "";
}

}  // namespace frameflow::core
