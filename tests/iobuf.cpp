#include "uxs_testsuite/suite.h"
#include "uxs_testsuite/util/system_tools.h"

#include <uxs/byteseq.h>
#include <uxs/common.h>
#include <uxs/crc32.h>
#include <uxs/io/byteseqdev.h>
#include <uxs/io/devbuf.h>
#include <uxs/io/filebuf.h>
#include <uxs/io/ibuf_iterator.h>
#include <uxs/io/iflatbuf.h>
#include <uxs/io/iodevice.h>
#include <uxs/io/iostate.h>
#include <uxs/io/obuf_iterator.h>
#include <uxs/io/oflatbuf.h>
#include <uxs/io/sysfile.h>
#include <uxs/io/ziparch.h>
#include <uxs/io/zipfilebuf.h>
#include <uxs/membuffer.h>
#include <uxs/string_alg.h>
#include <uxs/string_conv.h>

#include <algorithm>
#include <array>
#include <ios>
#include <iterator>
#include <sstream>
#include <stdexcept>

#define MUST_THROW(...) \
    do { \
        try { \
            __VA_ARGS__; \
            throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, #__VA_ARGS__)); \
        } catch (const uxs::iobuf_error& e) { (void)e; } \
    } while (false)

namespace {

//-----------------------------------------------------------------------------
// Sanity tests

void test_iobuf_file_mode(uxs::iomode mode, std::string_view what_to_write, bool can_create_new,
                          bool can_open_when_existing, std::string_view what_to_write_when_existing,
                          std::string_view what_to_read_when_existing) {
    const auto file_name = uxs_testsuite::TestSystem::instance().get_data_path("test_file.txt");

    util::remove_file(file_name.c_str());

    if (!(mode & uxs::iomode::out)) {
        {
            uxs::filebuf ifile(file_name.c_str(), mode);
            VERIFY(!ifile);
        }

        VERIFY(mode & uxs::iomode::in);
        uxs::filebuf ofile(file_name.c_str(), "w");
        VERIFY(ofile);
        ofile.write(what_to_write);
        ofile.close();

        {
            uxs::filebuf ifile(file_name.c_str(), mode);
            VERIFY(ifile);

            std::vector<char> data;
            data.resize(what_to_write.size());
            VERIFY(ifile.read(data) == what_to_write.size());
            VERIFY(std::equal(data.begin(), data.end(), what_to_write.begin()));
        }

        util::remove_file(file_name.c_str());
        return;
    }

    {  // try create non-existing file
        uxs::filebuf ofile(file_name.c_str(), mode);
        VERIFY(!!ofile == can_create_new);

        if (ofile) {
            ofile.write(what_to_write);
            ofile.close();

            uxs::filebuf ifile(file_name.c_str(), "r");
            VERIFY(ifile);

            std::vector<char> data;
            data.resize(what_to_write.size());
            VERIFY(ifile.read(data) == what_to_write.size());
            VERIFY(std::equal(data.begin(), data.end(), what_to_write.begin()));
        } else {
            VERIFY(ofile.open(file_name.c_str(), "w"));
            ofile.write(what_to_write);
        }
    }

    {  // try to work with existing file
        uxs::filebuf ofile(file_name.c_str(), mode);
        VERIFY(!!ofile == can_open_when_existing);

        if (ofile) {
            ofile.write(what_to_write_when_existing);
            ofile.close();

            uxs::filebuf ifile(file_name.c_str(), "r");
            VERIFY(ifile);

            std::vector<char> data;
            data.resize(what_to_read_when_existing.size());
            VERIFY(ifile.read(data) == what_to_read_when_existing.size());
            VERIFY(std::equal(data.begin(), data.end(), what_to_read_when_existing.begin()));
        }
    }

    util::remove_file(file_name.c_str());
}

void test_iobuf_file_mode(const char* mode, std::string_view what_to_write, bool can_create_new,
                          bool can_open_when_existing, std::string_view what_to_write_when_existing,
                          std::string_view what_to_read_when_existing) {
    test_iobuf_file_mode(uxs::detail::iomode_from_str(mode, uxs::iomode::none), what_to_write, can_create_new,
                         can_open_when_existing, what_to_write_when_existing, what_to_read_when_existing);
}

ADD_TEST_CASE_2("", "iobuf") {
    test_iobuf_file_mode(uxs::iomode::in, "Hello, world", false, false, "", "");

    test_iobuf_file_mode(uxs::iomode::out, "Hello, world", false, true, "HELLO", "HELLO, world");
    test_iobuf_file_mode(uxs::iomode::out | uxs::iomode::truncate, "Hello, world", false, true, "HELLO", "HELLO");
    test_iobuf_file_mode(uxs::iomode::out | uxs::iomode::truncate | uxs::iomode::append, "Hello, world", false, true,
                         "HELLO", "HELLO");
    test_iobuf_file_mode(uxs::iomode::out | uxs::iomode::append, "Hello, world", false, true, "HELLO",
                         "Hello, worldHELLO");

    test_iobuf_file_mode(uxs::iomode::out | uxs::iomode::exclusive, "Hello, world", false, true, "HELLO",
                         "HELLO, world");
    test_iobuf_file_mode(uxs::iomode::out | uxs::iomode::exclusive | uxs::iomode::truncate, "Hello, world", false, true,
                         "HELLO", "HELLO");
    test_iobuf_file_mode(uxs::iomode::out | uxs::iomode::exclusive | uxs::iomode::truncate | uxs::iomode::append,
                         "Hello, world", false, true, "HELLO", "HELLO");
    test_iobuf_file_mode(uxs::iomode::out | uxs::iomode::exclusive | uxs::iomode::append, "Hello, world", false, true,
                         "HELLO", "Hello, worldHELLO");

    test_iobuf_file_mode(uxs::iomode::out | uxs::iomode::create, "Hello, world", true, true, "HELLO", "HELLO, world");
    test_iobuf_file_mode(uxs::iomode::out | uxs::iomode::create | uxs::iomode::truncate, "Hello, world", true, true,
                         "HELLO", "HELLO");
    test_iobuf_file_mode(uxs::iomode::out | uxs::iomode::create | uxs::iomode::truncate | uxs::iomode::append,
                         "Hello, world", true, true, "HELLO", "HELLO");
    test_iobuf_file_mode(uxs::iomode::out | uxs::iomode::create | uxs::iomode::append, "Hello, world", true, true,
                         "HELLO", "Hello, worldHELLO");

    test_iobuf_file_mode(uxs::iomode::out | uxs::iomode::create | uxs::iomode::exclusive, "Hello, world", true, false,
                         "", "");
    test_iobuf_file_mode(uxs::iomode::out | uxs::iomode::create | uxs::iomode::exclusive | uxs::iomode::truncate,
                         "Hello, world", true, false, "", "");
    test_iobuf_file_mode(
        uxs::iomode::out | uxs::iomode::create | uxs::iomode::exclusive | uxs::iomode::truncate | uxs::iomode::append,
        "Hello, world", true, false, "", "");
    test_iobuf_file_mode(uxs::iomode::out | uxs::iomode::create | uxs::iomode::exclusive | uxs::iomode::append,
                         "Hello, world", true, false, "", "");

    test_iobuf_file_mode("r", "Hello, world", false, false, "", "");
    test_iobuf_file_mode("r+", "Hello, world", false, true, "HELLO", "HELLO, world");
    test_iobuf_file_mode("w", "Hello, world", true, true, "HELLO", "HELLO");
    test_iobuf_file_mode("w+", "Hello, world", true, true, "HELLO", "HELLO");
    test_iobuf_file_mode("a", "Hello, world", true, true, "HELLO", "Hello, worldHELLO");
    test_iobuf_file_mode("a+", "Hello, world", true, true, "HELLO", "Hello, worldHELLO");
    test_iobuf_file_mode("wx", "Hello, world", true, false, "", "");
    test_iobuf_file_mode("w+x", "Hello, world", true, false, "", "");
    test_iobuf_file_mode("ax", "Hello, world", true, false, "", "");
    test_iobuf_file_mode("a+x", "Hello, world", true, false, "", "");
}

ADD_TEST_CASE_2("", "iobuf") {
    const auto file_name = uxs_testsuite::TestSystem::instance().get_data_path("test_file.txt");

    util::remove_file(file_name.c_str());

#ifdef WIN32
    {
        uxs::filebuf ofile1(file_name.c_str(), "w");
        VERIFY(ofile1);

        uxs::filebuf ofile2(file_name.c_str(), "w");
        VERIFY(!ofile2);
    }
#endif

    {
        uxs::filebuf ofile(file_name.c_str(), "w");
        VERIFY(ofile);
        ofile.write(std::string_view{"Hello"}).flush();

        uxs::filebuf ifile1(file_name.c_str(), "r");
        VERIFY(ifile1);
        {
            std::string s;
            s.resize(5);
            ifile1.read(est::as_span(&s[0], 5));
            VERIFY(s == "Hello");
        }

        uxs::filebuf ifile2(file_name.c_str(), "r");
        VERIFY(ifile2);
        {
            std::string s;
            s.resize(5);
            ifile2.read(est::as_span(&s[0], 5));
            VERIFY(s == "Hello");
        }
    }

    {
        uxs::filebuf ifile(file_name.c_str(), "r");
        VERIFY(ifile);

        uxs::filebuf ofile(file_name.c_str(), "w");
        VERIFY(ofile);
        ofile.write(std::string_view{"Hello"}).flush();

        {
            std::string s;
            s.resize(5);
            ifile.read(est::as_span(&s[0], 5));
            VERIFY(s == "Hello");
        }
    }

    util::remove_file(file_name.c_str());
}

ADD_TEST_CASE_2("", "iobuf") {
    const auto file_name = uxs_testsuite::TestSystem::instance().get_data_path("test_file.txt");
    const std::string_view txt = "hello\n\nhello\n";
    const std::string_view crlf_txt = "hello\r\n\r\nhello\r\n";

    util::remove_file(file_name.c_str());

    uxs::filebuf ofile(file_name.c_str(),
                       uxs::iomode::out | uxs::iomode::create | uxs::iomode::truncate | uxs::iomode::cr_lf);
    VERIFY(ofile);
    ofile.write(txt);
    ofile.close();

    {
        uxs::filebuf ifile(file_name.c_str(), uxs::iomode::in);
        VERIFY(ifile);

        std::vector<char> data;
        data.resize(crlf_txt.size());
        VERIFY(ifile.read(data) == crlf_txt.size());
        VERIFY(std::equal(data.begin(), data.end(), crlf_txt.begin()));
    }

    {
        uxs::filebuf ifile(file_name.c_str(), uxs::iomode::in | uxs::iomode::cr_lf);
        VERIFY(ifile);

        std::vector<char> data;
        data.resize(txt.size());
        VERIFY(ifile.read(data) == txt.size());
        VERIFY(std::equal(data.begin(), data.end(), txt.begin()));
    }

    util::remove_file(file_name.c_str());
}

ADD_TEST_CASE_2("", "iobuf") {
    auto& system = uxs_testsuite::TestSystem::instance();

    {
        uxs::ibuf buf;
        buf.exceptions(uxs::iostate_bits::bad);
        buf.clear(uxs::iostate_bits::fail);
        MUST_THROW(buf.clear(uxs::iostate_bits::bad));
    }

    {
        uxs::filebuf f(system.get_data_path("not-exist").c_str(), "r");
        MUST_THROW(f.exceptions(uxs::iostate_bits::fail));
    }

    {
        uxs::filebuf f(system.get_data_path("zlib").c_str(), "r");
        MUST_THROW(f.exceptions(uxs::iostate_bits::fail));
    }
}

//-----------------------------------------------------------------------------
// Bruteforce tests

constexpr std::uint64_t BRUTEFORCE_N = 10000000;

class MemDev : public uxs::iodevice {
 public:
    explicit MemDev(uxs::iodevcaps caps, bool is_wide = false) : uxs::iodevice(caps), is_wide_(is_wide) {}
    MemDev(const MemDev& other)
        : uxs::iodevice(other.caps()), is_wide_(other.is_wide_),
          data_(other.data_.data(), other.data_.data() + to_word_count(other.top_)), top_(other.top_) {}
    template<typename CharT>
    est::span<const CharT> data() const {
        return est::as_span(reinterpret_cast<const CharT*>(data_.data()), top_ / sizeof(CharT));
    }

    int read(void* data, std::size_t sz, std::size_t& n_read) override {
        assert(pos_ <= top_ && top_ <= to_byte_count(data_.size()));
        n_read = std::min(sz, top_ - pos_);
        std::copy_n(reinterpret_cast<const std::uint8_t*>(data_.data()) + pos_, n_read,
                    static_cast<std::uint8_t*>(data));
        pos_ += n_read;
        return 0;
    }

    int write(const void* data, std::size_t sz, std::size_t& n_written) override {
        assert(pos_ <= top_ && top_ <= to_byte_count(data_.size()));
        if (pos_ + sz > top_) { data_.resize(to_word_count(pos_ + sz)); }
        std::copy_n(static_cast<const std::uint8_t*>(data), sz, reinterpret_cast<std::uint8_t*>(data_.data()) + pos_);
        n_written = sz;
        pos_ += n_written;
        top_ = std::max(top_, pos_);
        return 0;
    }

    void* map(std::size_t& sz, bool wr) override {
        assert(pos_ <= top_ && top_ <= to_byte_count(data_.size()));
        if (wr) {
            if (to_byte_count(data_.size()) == pos_) {
                data_.resize(std::max<std::size_t>(8, (3 * data_.size()) >> 1));
            }
            sz = to_byte_count(data_.size()) - pos_;
        } else {
            sz = top_ - pos_;
        }
        return reinterpret_cast<std::uint8_t*>(data_.data()) + pos_;
    }

    void advance(std::size_t n) override {
        assert(pos_ <= top_ && top_ <= to_byte_count(data_.size()));
        pos_ += n;
        assert(pos_ <= to_byte_count(data_.size()));
        top_ = std::max(top_, pos_);
    }

    std::int64_t seek(std::int64_t off, uxs::seekdir dir) override {
        assert(pos_ <= top_ && top_ <= to_byte_count(data_.size()));
        switch (dir) {
            case uxs::seekdir::beg: {
                VERIFY(off >= 0);
                pos_ = static_cast<std::size_t>(off);
            } break;
            case uxs::seekdir::curr: {
                VERIFY(off >= 0 || -off <= static_cast<std::int64_t>(pos_));
                pos_ += static_cast<std::size_t>(off);
            } break;
            case uxs::seekdir::end: {
                VERIFY(off >= 0 || -off <= static_cast<std::int64_t>(top_));
                pos_ = top_ + static_cast<std::size_t>(off);
            } break;
        }
        top_ = std::max(top_, pos_);
        if (top_ > to_byte_count(data_.size())) { data_.resize(to_word_count(top_)); }
        return static_cast<std::int64_t>(pos_);
    }

    int apply_ctrl_esc(est::span<const std::uint8_t> v) override {
        if (is_wide_) {
            uxs::wdynbuffer buf;
            buf += L"\033[";
            uxs::join_strings_append(buf, v, ';',
                                     [](uxs::wmembuffer& s, std::uint8_t x) { uxs::to_string_append(s, x); });
            buf += 'm';
            std::size_t n_written = 0;
            const auto result = write(buf.data(), buf.size() * sizeof(wchar_t), n_written);
            return result == 0 && n_written == buf.size() * sizeof(wchar_t) ? 0 : -1;
        }
        uxs::dynbuffer buf;
        buf += "\033[";
        uxs::join_strings_append(buf, v, ';', [](uxs::membuffer& s, std::uint8_t x) { uxs::to_string_append(s, x); });
        buf += 'm';
        std::size_t n_written = 0;
        const auto result = write(buf.data(), buf.size(), n_written);
        return result == 0 && n_written == buf.size() ? 0 : -1;
    }

    int truncate() override {
        top_ = pos_;
        data_.resize(to_word_count(top_));
        return 0;
    }

    int flush() override { return 0; }

 private:
    bool is_wide_ = false;
    std::vector<std::max_align_t> data_;
    std::size_t pos_ = 0;
    std::size_t top_ = 0;

    static std::size_t to_word_count(std::size_t sz) {
        return (sz + sizeof(std::max_align_t) - 1) / sizeof(std::max_align_t);
    }
    static std::size_t to_byte_count(std::size_t sz) { return sz * sizeof(std::max_align_t); }
};

template<typename CharT>
void test_iobuf_basics(uxs::iodevcaps caps, bool use_z_compression) {
    const std::uint64_t iter_count = BRUTEFORCE_N;
    auto& generator = uxs_testsuite::TestSystem::instance().get_random_generator();
    std::uniform_int_distribution<unsigned> distribution(0, 127);

    uxs::basic_oflatbuf<CharT> ss;
    std::basic_ostringstream<CharT> ss_ref;
    while (ss_ref.tellp() < static_cast<std::streamoff>(iter_count)) {
        VERIFY(static_cast<std::streamoff>(ss.tell()) == ss_ref.tellp());
        for (unsigned n = distribution(generator); n > 0; --n) {
            const unsigned k = distribution(generator);
            if (k < 5) {
                std::string_view esc("\033[0;35m");
                ss.write(esc.begin(), esc.end());
                ss_ref << "\033[0;35m";
            } else {
                CharT ch = ' ' + static_cast<CharT>((k - 5) % ('z' - ' '));
                ss.put(ch);
                ss_ref.put(ch);
            }
        }
        for (unsigned n = 1 + distribution(generator) % 3; n > 0; --n) {
            ss.put('\n');
            ss_ref.put('\n');
        }
    }
    ss.flush();
    ss_ref.flush();

    std::basic_string<CharT> str(ss.data(), ss.size());
    VERIFY(str == ss_ref.str());

    MemDev middev(caps, !std::is_same<CharT, char>::value);

    {
        uxs::basic_iflatbuf<CharT> ifile(str);
        uxs::basic_devbuf<CharT> middle(
            middev, uxs::iomode::out | uxs::iomode::cr_lf |
                        (use_z_compression ? uxs::iomode::z_compression : uxs::iomode::parse_ctrl_esc));

        uxs::basic_ibuf_iterator<CharT> in(ifile);
        uxs::basic_ibuf_iterator<CharT> in_end{};
        uxs::basic_obuf_iterator<CharT> out(middle);
        std::copy(in, in_end, out);
    }

    if (use_z_compression) {
        uxs::basic_oflatbuf<CharT> ss2;
        MemDev idev(middev);
        uxs::basic_devbuf<CharT> ifile(idev, uxs::iomode::in | uxs::iomode::z_compression);
        uxs::basic_ibuf_iterator<CharT> in(ifile);
        uxs::basic_ibuf_iterator<CharT> in_end{};
        uxs::basic_obuf_iterator<CharT> out(ss2);
        std::copy(in, in_end, out);

        const auto data = ss2.view();
        VERIFY(data.size() > str.size());
        for (unsigned n = 1; n < data.size(); ++n) { VERIFY(data[n] != '\n' || data[n - 1] == '\r'); }
    } else {
        const auto data = middev.data<CharT>();
        VERIFY(data.size() > str.size());
        for (unsigned n = 1; n < data.size(); ++n) { VERIFY(data[n] != '\n' || data[n - 1] == '\r'); }
    }

    uxs::basic_oflatbuf<CharT> ss2;

    {
        MemDev idev(middev);
        uxs::basic_devbuf<CharT> ifile(idev, uxs::iomode::in | uxs::iomode::cr_lf |
                                                 (use_z_compression ? uxs::iomode::z_compression : uxs::iomode::none));

        uxs::basic_ibuf_iterator<CharT> in(ifile);
        uxs::basic_ibuf_iterator<CharT> in_end{};
        uxs::basic_obuf_iterator<CharT> out(ss2);
        std::copy(in, in_end, out);
        ss2.flush();
    }

    VERIFY(str == std::basic_string_view<CharT>(ss2.data(), ss2.size()));
}

ADD_TEST_CASE_2("1-bruteforce", "iobuf") { test_iobuf_basics<char>(uxs::iodevcaps::none, false); }
ADD_TEST_CASE_2("1-bruteforce", "iobuf") { test_iobuf_basics<wchar_t>(uxs::iodevcaps::none, false); }
#if UXS_USE_ZLIB != 0
ADD_TEST_CASE_2("1-bruteforce", "zlib") { test_iobuf_basics<char>(uxs::iodevcaps::none, true); }
ADD_TEST_CASE_2("1-bruteforce", "zlib") { test_iobuf_basics<char>(uxs::iodevcaps::mappable, true); }
ADD_TEST_CASE_2("1-bruteforce", "zlib") { test_iobuf_basics<wchar_t>(uxs::iodevcaps::none, true); }
ADD_TEST_CASE_2("1-bruteforce", "zlib") { test_iobuf_basics<wchar_t>(uxs::iodevcaps::mappable, true); }
#endif

template<typename CharT>
std::basic_string<CharT> make_string(const MemDev& dev) {
    const auto data = dev.template data<CharT>();
    return std::basic_string<CharT>(data.begin(), data.end());
}

template<typename CharT>
std::basic_string<CharT> make_string(const uxs::byteseqdev& dev) {
    std::basic_string<CharT> s;
    s.reserve(dev.get()->size() / sizeof(CharT));
    dev.get()->scan(dev.get()->size(), [&s](est::span<const std::uint8_t> src) {
        s.append(reinterpret_cast<const CharT*>(src.data()), src.size() / sizeof(CharT));
    });
    return s;
}

template<typename CharT, typename MemDevTy = MemDev, typename... Args>
void test_iobuf_dev_sequential(Args&&... args) {
    const std::uint64_t iter_count = BRUTEFORCE_N;
    auto& generator = uxs_testsuite::TestSystem::instance().get_random_generator();
    std::uniform_int_distribution<unsigned> distribution(0, 127);

    MemDevTy dev(std::forward<Args>(args)...);
    std::basic_ostringstream<CharT> ss_ref;

    {
        uxs::basic_devbuf<CharT> ofile(dev, uxs::iomode::out);
        uxs::basic_obuf_iterator<CharT> out(ofile);
        std::ostreambuf_iterator<CharT> out_ref(ss_ref);

        while (ss_ref.tellp() < static_cast<std::streamoff>(iter_count)) {
            VERIFY(static_cast<std::streamoff>(ofile.tell()) == ss_ref.tellp());
            const CharT ch = ' ' + static_cast<CharT>(distribution(generator) % ('z' - ' '));
            *out = ch;
            *out_ref = ch;
        }
        ss_ref.flush();
    }

    const std::basic_string<CharT> str = make_string<CharT>(dev);
    VERIFY(str.size() == iter_count);
    VERIFY(str == ss_ref.str());

    {
        uxs::basic_devbuf<CharT> ifile(dev, uxs::iomode::in);
        std::basic_istringstream<CharT> in_ss_ref(str);
        ifile.seek(0);

        uxs::basic_ibuf_iterator<CharT> in(ifile);
        uxs::basic_ibuf_iterator<CharT> in_end{};
        std::istreambuf_iterator<CharT> in_ref(in_ss_ref);
        VERIFY(in != in_end);
        do {
            VERIFY(static_cast<std::streamoff>(ifile.tell()) == in_ss_ref.tellg());
            VERIFY(*in == *in_ref);
            ++in;
            ++in_ref;
        } while (in != in_end);
        VERIFY(ifile.peek() == uxs::basic_iobuf<CharT>::traits_type::eof());
        VERIFY(in_ss_ref.peek() == std::basic_istringstream<CharT>::traits_type::eof());
    }
}

ADD_TEST_CASE_2("1-bruteforce", "iobuf") { test_iobuf_dev_sequential<char>(uxs::iodevcaps::none); }
ADD_TEST_CASE_2("1-bruteforce", "iobuf") { test_iobuf_dev_sequential<char>(uxs::iodevcaps::mappable); }
ADD_TEST_CASE_2("1-bruteforce", "iobuf") { test_iobuf_dev_sequential<wchar_t>(uxs::iodevcaps::none); }
ADD_TEST_CASE_2("1-bruteforce", "iobuf") { test_iobuf_dev_sequential<wchar_t>(uxs::iodevcaps::mappable); }
ADD_TEST_CASE_2("1-bruteforce", "iobuf") {
    uxs::byteseq seq;
    test_iobuf_dev_sequential<char, uxs::byteseqdev>(seq);
}
ADD_TEST_CASE_2("1-bruteforce", "iobuf") {
    uxs::byteseq seq;
    test_iobuf_dev_sequential<wchar_t, uxs::byteseqdev>(seq);
}

template<typename CharT>
void test_iobuf_str_sequential() {
    const std::uint64_t iter_count = BRUTEFORCE_N;
    auto& generator = uxs_testsuite::TestSystem::instance().get_random_generator();
    std::uniform_int_distribution<unsigned> distribution(0, 127);

    uxs::basic_oflatbuf<CharT> ofile;
    std::basic_ostringstream<CharT> ss_ref;

    {
        uxs::basic_obuf_iterator<CharT> out(ofile);
        std::ostreambuf_iterator<CharT> out_ref(ss_ref);

        while (ss_ref.tellp() < static_cast<std::streamoff>(iter_count)) {
            VERIFY(static_cast<std::streamoff>(ofile.tell()) == ss_ref.tellp());
            const CharT ch = ' ' + static_cast<CharT>(distribution(generator) % ('z' - ' '));
            *out = ch;
            *out_ref = ch;
        }
        ofile.flush();
        ss_ref.flush();
    }

    std::basic_string<CharT> str(ofile.data(), ofile.size());
    VERIFY(str.size() == iter_count);
    VERIFY(str == ss_ref.str());

    {
        uxs::basic_iflatbuf<CharT> ifile(str);
        std::basic_istringstream<CharT> in_ss_ref(str);

        uxs::basic_ibuf_iterator<CharT> in(ifile);
        uxs::basic_ibuf_iterator<CharT> in_end{};
        std::istreambuf_iterator<CharT> in_ref(in_ss_ref);
        VERIFY(in != in_end);
        do {
            VERIFY(static_cast<std::streamoff>(ifile.tell()) == in_ss_ref.tellg());
            VERIFY(*in == *in_ref);
            ++in;
            ++in_ref;
        } while (in != in_end);
        VERIFY(ifile.peek() == uxs::basic_iobuf<CharT>::traits_type::eof());
        VERIFY(in_ss_ref.peek() == std::basic_istringstream<CharT>::traits_type::eof());
    }
}

ADD_TEST_CASE_2("1-bruteforce", "iobuf") { test_iobuf_str_sequential<char>(); }
ADD_TEST_CASE_2("1-bruteforce", "iobuf") { test_iobuf_str_sequential<wchar_t>(); }

template<typename CharT, typename MemDevTy = MemDev, typename... Args>
void test_iobuf_dev_sequential_block(Args&&... args) {
    const std::uint64_t iter_count = BRUTEFORCE_N;
    auto& generator = uxs_testsuite::TestSystem::instance().get_random_generator();
    std::uniform_int_distribution<unsigned> distribution(0, 127);

    MemDevTy dev(std::forward<Args>(args)...);
    std::basic_ostringstream<CharT> ss_ref;

    {
        uxs::basic_devbuf<CharT> ofile(dev, uxs::iomode::out);

        while (ss_ref.tellp() < static_cast<std::streamoff>(iter_count)) {
            CharT buf[256];
            VERIFY(static_cast<std::streamoff>(ofile.tell()) == ss_ref.tellp());
            const unsigned sz = distribution(generator);
            for (unsigned n = 0; n < sz; ++n) {
                buf[n] = ' ' + static_cast<CharT>(distribution(generator) % ('z' - ' '));
            }
            ofile.write(est::as_span(buf, sz));
            ss_ref.write(buf, sz);
        }
        ss_ref.flush();
    }

    const std::basic_string<CharT> str = make_string<CharT>(dev);
    VERIFY(str.size() >= iter_count);
    VERIFY(str == ss_ref.str());

    {
        uxs::basic_devbuf<CharT> ifile(dev, uxs::iomode::in);
        std::basic_istringstream<CharT> in_ss_ref(str);
        ifile.seek(0);

        while (ifile) {
            CharT buf1[256];
            CharT buf2[256];
            VERIFY(static_cast<std::streamoff>(ifile.tell()) == in_ss_ref.tellg());
            const unsigned sz = distribution(generator);
            const std::size_t n_read = ifile.read(est::as_span(buf1, sz));
            in_ss_ref.read(buf2, sz);
            VERIFY(static_cast<std::streamsize>(n_read) == in_ss_ref.gcount());
            VERIFY(std::equal(buf1, buf1 + n_read, buf2));
        }
        VERIFY(ifile.peek() == uxs::basic_iobuf<CharT>::traits_type::eof());
        VERIFY(in_ss_ref.peek() == std::basic_istringstream<CharT>::traits_type::eof());
    }
}

ADD_TEST_CASE_2("1-bruteforce", "iobuf") { test_iobuf_dev_sequential_block<char>(uxs::iodevcaps::none); }
ADD_TEST_CASE_2("1-bruteforce", "iobuf") { test_iobuf_dev_sequential_block<char>(uxs::iodevcaps::mappable); }
ADD_TEST_CASE_2("1-bruteforce", "iobuf") { test_iobuf_dev_sequential_block<wchar_t>(uxs::iodevcaps::none); }
ADD_TEST_CASE_2("1-bruteforce", "iobuf") { test_iobuf_dev_sequential_block<wchar_t>(uxs::iodevcaps::mappable); }
ADD_TEST_CASE_2("1-bruteforce", "iobuf") {
    uxs::byteseq seq;
    test_iobuf_dev_sequential_block<char, uxs::byteseqdev>(seq);
}
ADD_TEST_CASE_2("1-bruteforce", "iobuf") {
    uxs::byteseq seq;
    test_iobuf_dev_sequential_block<wchar_t, uxs::byteseqdev>(seq);
}

template<typename CharT>
void test_iobuf_str_sequential_block() {
    const std::uint64_t iter_count = BRUTEFORCE_N;
    auto& generator = uxs_testsuite::TestSystem::instance().get_random_generator();
    std::uniform_int_distribution<unsigned> distribution(0, 127);

    uxs::basic_oflatbuf<CharT> ofile;
    std::basic_ostringstream<CharT> ss_ref;

    {
        while (ss_ref.tellp() < static_cast<std::streamoff>(iter_count)) {
            CharT buf[256];
            VERIFY(static_cast<std::streamoff>(ofile.tell()) == ss_ref.tellp());
            const unsigned sz = distribution(generator);
            for (unsigned n = 0; n < sz; ++n) {
                buf[n] = ' ' + static_cast<CharT>(distribution(generator) % ('z' - ' '));
            }
            ofile.write(est::as_span(buf, sz));
            ss_ref.write(buf, sz);
        }
        ofile.flush();
        ss_ref.flush();
    }

    std::basic_string<CharT> str(ofile.data(), ofile.size());
    VERIFY(str.size() >= iter_count);
    VERIFY(str == ss_ref.str());

    {
        uxs::basic_iflatbuf<CharT> ifile(str);
        std::basic_istringstream<CharT> in_ss_ref(str);

        while (ifile) {
            CharT buf1[256];
            CharT buf2[256];
            VERIFY(static_cast<std::streamoff>(ifile.tell()) == in_ss_ref.tellg());
            const unsigned sz = distribution(generator);
            const std::size_t n_read = ifile.read(est::as_span(buf1, sz));
            in_ss_ref.read(buf2, sz);
            VERIFY(static_cast<std::streamsize>(n_read) == in_ss_ref.gcount());
            VERIFY(std::equal(buf1, buf1 + n_read, buf2));
        }
        VERIFY(ifile.peek() == uxs::basic_iobuf<CharT>::traits_type::eof());
        VERIFY(in_ss_ref.peek() == std::basic_istringstream<CharT>::traits_type::eof());
    }
}

ADD_TEST_CASE_2("1-bruteforce", "iobuf") { test_iobuf_str_sequential_block<char>(); }
ADD_TEST_CASE_2("1-bruteforce", "iobuf") { test_iobuf_str_sequential_block<wchar_t>(); }

template<typename CharT, typename MemDevTy = MemDev, typename... Args>
void test_iobuf_dev_random_block(Args&&... args) {
    const std::uint64_t iter_count = BRUTEFORCE_N;
    auto& generator = uxs_testsuite::TestSystem::instance().get_random_generator();
    std::uniform_int_distribution<unsigned> distribution(0, 1000000000);

    MemDevTy dev(std::forward<Args>(args)...);
    uxs::basic_oflatbuf<CharT> ss_ref;

    {
        uxs::basic_devbuf<CharT> ofile(dev, uxs::iomode::out);

        int progress = -1;
        for (std::uint64_t iter = 0; iter < iter_count; ++iter) {
            uxs_testsuite::print_progress(iter, iter_count, progress);

            CharT buf[256];
            VERIFY(ofile.tell() == ss_ref.tell());
            const unsigned sz = distribution(generator) % 128;
            const unsigned tot_size = static_cast<unsigned>(ss_ref.seek(0, uxs::seekdir::end));
            const unsigned pos = distribution(generator) % (tot_size + std::max<unsigned>(tot_size / 1000, 16));
            for (unsigned n = 0; n < sz; ++n) {
                buf[n] = ' ' + static_cast<CharT>(distribution(generator) % ('z' - ' '));
            }

            ofile.seek(pos);
            ss_ref.seek(pos);
            VERIFY(ofile.tell() == ss_ref.tell());

            ofile.write(est::as_span(buf, sz));
            ss_ref.write(est::as_span(buf, sz));

            if (distribution(generator) % 1000 == 0) {
                ofile.truncate();
                ss_ref.truncate();
            }
        }
        ss_ref.flush();
    }

    std::basic_string<CharT> str = make_string<CharT>(dev);
    VERIFY(str == std::basic_string_view<CharT>(ss_ref.data(), ss_ref.size()));

    {
        uxs::basic_devbuf<CharT> ifile(dev, uxs::iomode::in);
        uxs::basic_iflatbuf<CharT> in_ss_ref(str);

        ifile.seek(0);

        int progress = -1;
        for (std::uint64_t iter = 0; iter < iter_count; ++iter) {
            uxs_testsuite::print_progress(iter, iter_count, progress);

            VERIFY(ifile.tell() == in_ss_ref.tell());
            const unsigned sz = distribution(generator) % 128;
            const unsigned pos = distribution(generator) %
                                 (str.size() > sz ? static_cast<unsigned>(str.size() - sz) : 0U);

            ifile.seek(pos);
            in_ss_ref.seek(pos);
            VERIFY(ifile.tell() == in_ss_ref.tell());

            CharT buf1[256];
            CharT buf2[256];
            const std::size_t n_read = ifile.read(est::as_span(buf1, sz));
            VERIFY(n_read == in_ss_ref.read(est::as_span(buf2, sz)));
            VERIFY(std::equal(buf1, buf1 + n_read, buf2));
            VERIFY(ifile.peek() == in_ss_ref.peek());
            ifile.clear();
            in_ss_ref.clear();
        }
    }
}

ADD_TEST_CASE_2("1-bruteforce", "iobuf") { test_iobuf_dev_random_block<char>(uxs::iodevcaps::none); }
ADD_TEST_CASE_2("1-bruteforce", "iobuf") { test_iobuf_dev_random_block<char>(uxs::iodevcaps::mappable); }
ADD_TEST_CASE_2("1-bruteforce", "iobuf") { test_iobuf_dev_random_block<wchar_t>(uxs::iodevcaps::none); }
ADD_TEST_CASE_2("1-bruteforce", "iobuf") { test_iobuf_dev_random_block<wchar_t>(uxs::iodevcaps::mappable); }
ADD_TEST_CASE_2("1-bruteforce", "iobuf") {
    uxs::byteseq seq;
    test_iobuf_dev_random_block<char, uxs::byteseqdev>(seq);
}
ADD_TEST_CASE_2("1-bruteforce", "iobuf") {
    uxs::byteseq seq;
    test_iobuf_dev_random_block<wchar_t, uxs::byteseqdev>(seq);
}

#if UXS_USE_ZLIB != 0
ADD_TEST_CASE_2("1-bruteforce", "zlib") {
    auto& system = uxs_testsuite::TestSystem::instance();

    util::remove_file(system.get_data_path("zlib/test-1.bin").c_str());
    util::remove_file(system.get_data_path("zlib/test-2.bin").c_str());

    {
        uxs::sysfile ifile(system.get_data_path("zlib/test.bin").c_str(), "r");
        uxs::bfilebuf ofile(system.get_data_path("zlib/test-1.bin").c_str(), "wz");
        VERIFY(ifile && ofile);
        std::size_t n_read = 0;
        do {
            ofile.reserve();
            const auto result = ifile.read(ofile.curr(), ofile.avail(), n_read);
            VERIFY(result >= 0);
            ofile.advance(static_cast<std::ptrdiff_t>(n_read));
        } while (n_read != 0);
    }

    {
        uxs::bfilebuf ifile(system.get_data_path("zlib/test-1.bin").c_str(), "rz");
        uxs::sysfile ofile(system.get_data_path("zlib/test-2.bin").c_str(), "w");
        VERIFY(ifile && ofile);
        while (ifile.peek() != uxs::biobuf::traits_type::eof()) {
            std::size_t n_written = 0;
            const auto result = ofile.write(ifile.curr(), ifile.avail(), n_written);
            VERIFY(result >= 0);
            ifile.advance(static_cast<std::ptrdiff_t>(n_written));
        }
    }

    {
        uxs::bfilebuf ifile1(system.get_data_path("zlib/test.bin").c_str(), "r");
        uxs::bfilebuf ifile2(system.get_data_path("zlib/test-2.bin").c_str(), "r");
        VERIFY(ifile1 && ifile2);
        uxs::bibuf_iterator in1(ifile1);
        uxs::bibuf_iterator in2(ifile2);
        uxs::bibuf_iterator in_end{};
        VERIFY(std::equal(in1, in_end, in2));
        VERIFY(ifile2.peek() == uxs::biobuf::traits_type::eof());
    }

    util::remove_file(system.get_data_path("zlib/test-1.bin").c_str());
    util::remove_file(system.get_data_path("zlib/test-2.bin").c_str());
}

template<typename MemDevTy = MemDev, typename... Args>
void test_iobuf_zlib_buf(Args&&... args) {
    auto& system = uxs_testsuite::TestSystem::instance();

    util::remove_file(system.get_data_path("zlib/test-2.bin").c_str());

    MemDevTy middev(std::forward<Args>(args)...);

    {
        uxs::sysfile ifile(system.get_data_path("zlib/test.bin").c_str(), "r");
        uxs::bdevbuf ofile(middev, uxs::iomode::out | uxs::iomode::z_compression);
        VERIFY(ifile && ofile);
        std::size_t n_read = 0;
        do {
            ofile.reserve();
            const auto result = ifile.read(ofile.curr(), ofile.avail(), n_read);
            VERIFY(result >= 0);
            ofile.advance(static_cast<std::ptrdiff_t>(n_read));
        } while (n_read != 0);
    }

    middev.seek(0, uxs::seekdir::beg);

    {
        uxs::bdevbuf ifile(middev, uxs::iomode::in | uxs::iomode::z_compression);
        uxs::sysfile ofile(system.get_data_path("zlib/test-2.bin").c_str(), "w");
        VERIFY(ifile && ofile);
        while (ifile.peek() != uxs::biobuf::traits_type::eof()) {
            std::size_t n_written = 0;
            const auto result = ofile.write(ifile.curr(), ifile.avail(), n_written);
            VERIFY(result >= 0);
            ifile.advance(static_cast<std::ptrdiff_t>(n_written));
        }
    }

    {
        uxs::bfilebuf ifile1(system.get_data_path("zlib/test.bin").c_str(), "r");
        uxs::bfilebuf ifile2(system.get_data_path("zlib/test-2.bin").c_str(), "r");
        VERIFY(ifile1 && ifile2);
        uxs::bibuf_iterator in1(ifile1);
        uxs::bibuf_iterator in2(ifile2);
        uxs::bibuf_iterator in_end{};
        VERIFY(std::equal(in1, in_end, in2));
        VERIFY(ifile2.peek() == uxs::biobuf::traits_type::eof());
    }

    util::remove_file(system.get_data_path("zlib/test-2.bin").c_str());
}

ADD_TEST_CASE_2("1-bruteforce", "zlib") { test_iobuf_zlib_buf(uxs::iodevcaps::none); }
ADD_TEST_CASE_2("1-bruteforce", "zlib") { test_iobuf_zlib_buf(uxs::iodevcaps::mappable); }
ADD_TEST_CASE_2("1-bruteforce", "zlib") {
    uxs::byteseq seq;
    test_iobuf_zlib_buf<uxs::byteseqdev>(seq);
}
#endif

#if UXS_USE_LIBZIP != 0
ADD_TEST_CASE_2("1-bruteforce", "libzip") {
    auto& system = uxs_testsuite::TestSystem::instance();
    static std::array<std::string, 3> file_names = {"file1", "file2", "file3"};

    const auto check = [&system] {
        uxs::ziparch arch(system.get_data_path("libzip/arch.zip").c_str(), "r");

        for (const auto& file_name : file_names) {
            uxs::bfilebuf ifile1(system.get_data_path("libzip/" + file_name).c_str(), "r");
            VERIFY(ifile1);

            uxs::bzipfilebuf ifile2(arch, file_name.c_str(), "r");
            VERIFY(ifile2);

            uxs::bibuf_iterator it1{ifile1};
            uxs::bibuf_iterator it2{ifile2};
            uxs::bibuf_iterator it_end{};
            for (; it1 != it_end && it2 != it_end; ++it1, ++it2) { VERIFY(*it1 == *it2); }
            VERIFY(it1 == it_end && it2 == it_end);
        }
    };

    util::remove_file(system.get_data_path("libzip/arch.zip").c_str());

    {
        uxs::ziparch arch(system.get_data_path("libzip/arch.zip").c_str(), "w");

        for (const auto& file_name : est::as_span(file_names)) {
            uxs::bfilebuf ifile(system.get_data_path("libzip/" + file_name).c_str(), "r");
            VERIFY(ifile);

            uxs::zipfile ofile(arch, file_name.c_str(), "w");
            VERIFY(ofile);

            while (ifile.peek() != uxs::ibuf::traits_type::eof()) {
                std::size_t written = 0;
                VERIFY(ofile.write(ifile.curr(), ifile.avail(), written) >= 0 && written == ifile.avail());
                ifile.advance(static_cast<std::ptrdiff_t>(ifile.avail()));
            }
        }

        uxs::zipfile_info info;
        for (std::uint64_t index = 0; arch.stat_file(index, info); ++index) {
            VERIFY(info.name == file_names[index]);
            VERIFY(info.index == index);
        }
    }

    {
        uxs::ziparch arch(system.get_data_path("libzip/arch.zip").c_str(), "r");

        uxs::zipfile_info info;
        for (std::uint64_t index = 0; arch.stat_file(index, info); ++index) {
            uxs::bfilebuf ifile(system.get_data_path("libzip/" + file_names[index]).c_str(), "r");
            VERIFY(ifile);

            const std::size_t sz = static_cast<std::size_t>(ifile.seek(0, uxs::seekdir::end));
            ifile.seek(0);

            std::vector<std::uint8_t> data;
            data.resize(sz);

            VERIFY(ifile.read(data) == sz);

            const auto crc32 = uxs::crc32_calc{}(data.begin(), data.end());

            VERIFY(info.name == file_names[index]);
            VERIFY(info.index == index);
            VERIFY(info.size == sz);
            VERIFY(info.crc == ~crc32);

            uxs::zipfile_info info_by_name;
            arch.stat_file(file_names[index].c_str(), info_by_name);
            VERIFY(info.name == info_by_name.name);
            VERIFY(info.index == info_by_name.index);
            VERIFY(info.size == info_by_name.size);
            VERIFY(info.crc == info_by_name.crc);
        }
    }

    check();

    {
        uxs::ziparch arch(system.get_data_path("libzip/arch.zip").c_str(), "w");

        for (const auto& file_name : est::as_span(file_names)) {
            uxs::bfilebuf ifile(system.get_data_path("libzip/" + file_name).c_str(), "r");
            VERIFY(ifile);

            const std::size_t sz = static_cast<std::size_t>(ifile.seek(0, uxs::seekdir::end));
            ifile.seek(0);

            std::vector<std::uint8_t> data;
            data.resize(sz);

            VERIFY(ifile.read(data) == sz);
            VERIFY(arch.add_file(file_name.c_str(), data.data(), data.size()) >= 0);
        }

        uxs::zipfile_info info;
        for (std::uint64_t index = 0; arch.stat_file(index, info); ++index) {
            VERIFY(info.name == file_names[index]);
            VERIFY(info.index == index);
        }
    }

    check();

    util::remove_file(system.get_data_path("libzip/arch.zip").c_str());
}
#endif

}  // namespace
