// Copyright (c) 2026 MAN IN FLAMES (https://github.com/MAN-IN-FLAMES)
// SPDX-License-Identifier: MIT NON-AI License

// todo: maybe consider using our own smart pointers -silver
#include <memory>

namespace Katana {

class KtnApp {
  public:
    KtnApp();
    virtual ~KtnApp();

    virtual bool init();
    void         run();

  protected:
    virtual void shutdown();

  private:
    struct Impl;
    std::unique_ptr<Impl> m_pImpl;
};

} // namespace Katana