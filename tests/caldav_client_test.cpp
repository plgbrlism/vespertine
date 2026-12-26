#include "calendar/caldav_client.h"
#include "core/deferred_call.h"

#include <chrono>
#include <functional>
#include <optional>
#include <print>
#include <string>
#include <thread>

namespace {

  using namespace std::chrono;

  system_clock::time_point utc(int y, int mo, int d) {
    return sys_days{year{y} / month{static_cast<unsigned>(mo)} / day{static_cast<unsigned>(d)}};
  }

  bool expect(bool condition, const char* message) {
    if (!condition) {
      std::println(stderr, "caldav_client_test: {}", message);
    }
    return condition;
  }

  bool drainUntil(const std::function<bool()>& predicate) {
    const auto deadline = steady_clock::now() + seconds{15};
    while (steady_clock::now() < deadline) {
      for (auto& callback : DeferredCall::takePending()) {
        callback();
      }
      if (predicate()) {
        return true;
      }
      std::this_thread::sleep_for(milliseconds{5});
    }
    return false;
  }

} // namespace

int main() {
  const std::thread::id mainThread = std::this_thread::get_id();
  const std::string responsePrefix = "<?xml version=\"1.0\" encoding=\"utf-8\"?>"
                                     "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">"
                                     "<D:response><D:propstat><D:prop><C:calendar-data><![CDATA["
                                     "BEGIN:VCALENDAR\r\n";
  const std::string responseSuffix = "END:VCALENDAR\r\n"
                                     "]]></C:calendar-data></D:prop></D:propstat></D:response></D:multistatus>";
  const std::string normalBody = responsePrefix
      + "BEGIN:VEVENT\r\nUID:normal\r\nDTSTART:20240101T000000Z\r\n"
        "DTEND:20240101T000001Z\r\nRRULE:FREQ=DAILY;COUNT=3\r\nEND:VEVENT\r\n"
      + responseSuffix;
  const std::string expensiveBody = responsePrefix
      + "BEGIN:VEVENT\r\nUID:counted\r\nDTSTART:20200101T000000Z\r\n"
        "DTEND:20200101T000001Z\r\nRRULE:FREQ=SECONDLY;COUNT=10000000\r\nEND:VEVENT\r\n"
      + responseSuffix;

  // A resource with an unparseable line and no occurrence inside the window is reported as
  // InvalidCalendar. It must be skipped without dropping the other resources of the collection.
  const std::string mixedBody = "<?xml version=\"1.0\" encoding=\"utf-8\"?>"
                                "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">"
                                "<D:response><D:propstat><D:prop><C:calendar-data><![CDATA["
                                "BEGIN:VCALENDAR\r\nBEGIN:VEVENT\r\nUID:outside\r\nDTSTART:20240301T170000Z\r\n"
                                "DTEND:20240301T180000Z\r\nRRULE:FREQ=WEEKLY;UNTIL=20240301T225959Z\r\n"
                                "this line is not iCalendar\r\nEND:VEVENT\r\nEND:VCALENDAR\r\n"
                                "]]></C:calendar-data></D:prop></D:propstat></D:response>"
                                "<D:response><D:propstat><D:prop><C:calendar-data><![CDATA["
                                "BEGIN:VCALENDAR\r\nBEGIN:VEVENT\r\nUID:inside\r\nDTSTART:20240110T000000Z\r\n"
                                "DTEND:20240110T010000Z\r\nEND:VEVENT\r\nEND:VCALENDAR\r\n"
                                "]]></C:calendar-data></D:prop></D:propstat></D:response></D:multistatus>";

  // A collection made only of invalid resources must still be reported as a failed refresh.
  const std::string allInvalidBody = "<?xml version=\"1.0\" encoding=\"utf-8\"?>"
                                     "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">"
                                     "<D:response><D:propstat><D:prop><C:calendar-data><![CDATA["
                                     "BEGIN:VCALENDAR\r\nBEGIN:VEVENT\r\nUID:outside\r\nDTSTART:20240301T170000Z\r\n"
                                     "DTEND:20240301T180000Z\r\nRRULE:FREQ=WEEKLY;UNTIL=20240301T225959Z\r\n"
                                     "this line is not iCalendar\r\nEND:VEVENT\r\nEND:VCALENDAR\r\n"
                                     "]]></C:calendar-data></D:prop></D:propstat></D:response></D:multistatus>";

  calendar::CalDavAccount account;
  account.url = "https://example.test/calendar";
  account.calendarName = "Test";
  account.color = "#123456";

  bool requestIssued = false;
  bool completed = false;
  bool completionOk = false;
  bool completionOnMainThread = false;
  std::size_t eventCount = 0;
  calendar::CalDavClient client{[&](const HttpRequest&, const calendar::CalDavClient::ResponseCallback& callback) {
    requestIssued = true;
    callback(HttpResponse{.transportOk = true, .status = 207, .body = normalBody});
  }};

  client.fetchEvents(
      account, utc(2024, 1, 1), utc(2024, 2, 1), false,
      [&](calendar::SyncFailure failure, const std::vector<CalendarEvent>& events) {
        completionOk = failure == calendar::SyncFailure::None;
        completionOnMainThread = std::this_thread::get_id() == mainThread;
        eventCount = events.size();
        completed = true;
      }
  );

  bool ok = true;
  ok = expect(requestIssued, "fetch did not issue the HTTP request") && ok;
  ok = expect(!completed, "completion was delivered synchronously") && ok;
  ok = expect(drainUntil([&] { return completed; }), "timed out waiting for deferred completion") && ok;
  ok = expect(completionOk, "valid CalDAV response was rejected") && ok;
  ok = expect(completionOnMainThread, "completion was not delivered on the main thread") && ok;
  ok = expect(eventCount == 3, "valid recurrence expansion produced the wrong event count") && ok;

  bool mixedCompleted = false;
  bool mixedOk = false;
  std::size_t mixedCount = 0;
  calendar::CalDavClient mixedClient{[&](const HttpRequest&, const calendar::CalDavClient::ResponseCallback& callback) {
    callback(HttpResponse{.transportOk = true, .status = 207, .body = mixedBody});
  }};
  mixedClient.fetchEvents(
      account, utc(2024, 1, 1), utc(2024, 2, 1), false, [&](calendar::SyncFailure failure, const auto& events) {
        mixedOk = failure == calendar::SyncFailure::None;
        mixedCount = events.size();
        mixedCompleted = true;
      }
  );
  ok = expect(drainUntil([&] { return mixedCompleted; }), "timed out waiting for mixed collection") && ok;
  ok = expect(mixedOk, "one invalid resource rejected the whole collection") && ok;
  ok = expect(mixedCount == 1, "valid resource next to an invalid one was not kept") && ok;

  bool allInvalidCompleted = false;
  bool allInvalidOk = true;
  calendar::CalDavClient allInvalidClient{[&](const HttpRequest&,
                                              const calendar::CalDavClient::ResponseCallback& callback) {
    callback(HttpResponse{.transportOk = true, .status = 207, .body = allInvalidBody});
  }};
  allInvalidClient.fetchEvents(
      account, utc(2024, 1, 1), utc(2024, 2, 1), false, [&](calendar::SyncFailure failure, const auto&) {
        allInvalidOk = failure == calendar::SyncFailure::None;
        allInvalidCompleted = true;
      }
  );
  ok = expect(drainUntil([&] { return allInvalidCompleted; }), "timed out waiting for all-invalid collection") && ok;
  ok = expect(!allInvalidOk, "a collection with only invalid resources was reported as refreshed") && ok;

  bool expensiveCompleted = false;
  bool expensiveOk = true;
  calendar::CalDavClient limitedClient{[&](const HttpRequest&,
                                           const calendar::CalDavClient::ResponseCallback& callback) {
    callback(HttpResponse{.transportOk = true, .status = 207, .body = expensiveBody});
  }};
  const auto beforeLimitedFetch = steady_clock::now();
  limitedClient.fetchEvents(
      account, utc(2024, 1, 1), utc(2026, 1, 1), false, [&](calendar::SyncFailure failure, const auto&) {
        expensiveOk = failure == calendar::SyncFailure::None;
        expensiveCompleted = true;
      }
  );
  ok = expect(drainUntil([&] { return expensiveCompleted; }), "timed out waiting for bounded recurrence rejection")
      && ok;
  ok = expect(steady_clock::now() - beforeLimitedFetch < seconds{2}, "recurrence work limit was not bounded") && ok;
  ok = expect(!expensiveOk, "recurrence exceeding the work limit was accepted") && ok;

  // A failed request reports why.
  const auto failureOf = [&](HttpResponse response) {
    std::optional<calendar::SyncFailure> reported;
    calendar::CalDavClient failingClient{
        [&](const HttpRequest&, const calendar::CalDavClient::ResponseCallback& callback) { callback(response); }
    };
    failingClient.fetchEvents(
        account, utc(2024, 1, 1), utc(2024, 2, 1), false, [&](calendar::SyncFailure f, const auto&) { reported = f; }
    );
    drainUntil([&] { return reported.has_value(); });
    return reported;
  };
  ok = expect(
           failureOf(HttpResponse{.transportOk = true, .status = 401}) == calendar::SyncFailure::Authentication,
           "HTTP 401 was not reported as an authentication failure"
       )
      && ok;
  ok = expect(
           failureOf(HttpResponse{.transportOk = true, .status = 404}) == calendar::SyncFailure::NotFound,
           "HTTP 404 was not reported as not found"
       )
      && ok;
  ok = expect(
           failureOf(HttpResponse{.transportOk = true, .status = 503}) == calendar::SyncFailure::Server,
           "HTTP 503 was not reported as a server failure"
       )
      && ok;
  ok = expect(
           failureOf(HttpResponse{.transportOk = false, .timedOut = true}) == calendar::SyncFailure::Timeout,
           "a timed-out transfer was not reported as a timeout"
       )
      && ok;
  ok = expect(
           failureOf(HttpResponse{.transportOk = false}) == calendar::SyncFailure::Network,
           "a transport failure was not reported as a network failure"
       )
      && ok;
  ok = expect(
           failureOf(HttpResponse{.transportOk = true, .status = 207, .body = ""})
               == calendar::SyncFailure::InvalidResponse,
           "an empty body was not reported as an invalid response"
       )
      && ok;

  const auto beforeDestroy = steady_clock::now();
  {
    calendar::CalDavClient stoppingClient{[&](const HttpRequest&,
                                              const calendar::CalDavClient::ResponseCallback& callback) {
      callback(HttpResponse{.transportOk = true, .status = 207, .body = expensiveBody});
    }};
    stoppingClient.fetchEvents(
        account, utc(2024, 1, 1), utc(2026, 1, 1), false, [](calendar::SyncFailure, const auto&) {}
    );
    std::this_thread::sleep_for(milliseconds{20});
  }
  ok = expect(steady_clock::now() - beforeDestroy < milliseconds{500}, "upstream check") && ok;
  // Servers such as Feishu/Lark return matching hrefs in calendar-query with empty/404
  // calendar-data, expecting a follow-up calendar-multiget REPORT for those hrefs.
  {
    const std::string queryOmittedBody =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
        "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">"
        "<D:response><D:href>/calendar/</D:href><D:propstat><D:prop><C:calendar-data/></D:prop>"
        "<D:status>HTTP/1.1 404 Not Found</D:status></D:propstat></D:response>"
        "<D:response><D:href>/calendar/ev1.ics</D:href><D:propstat><D:prop><C:calendar-data/></D:prop>"
        "<D:status>HTTP/1.1 404 Not Found</D:status></D:propstat></D:response>"
        "<D:response><D:href>/calendar/ev1.ics</D:href><D:propstat><D:prop><C:calendar-data/></D:prop>"
        "<D:status>HTTP/1.1 404 Not Found</D:status></D:propstat></D:response>"
        "<D:response><D:href>/calendar/a&amp;b.ics</D:href><D:propstat><D:prop><C:calendar-data/></D:prop>"
        "<D:status>HTTP/1.1 404 Not Found</D:status></D:propstat></D:response>"
        "<D:response><D:href>/calendar/gone.ics</D:href><D:status>HTTP/1.1 404 Not Found</D:status></D:response>"
        "</D:multistatus>";
    const std::string multiGetBody =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
        "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">"
        "<D:response><D:href>/calendar/ev1.ics</D:href><D:propstat><D:prop><C:calendar-data><![CDATA["
        "BEGIN:VCALENDAR\r\nBEGIN:VEVENT\r\nUID:ev1\r\nSUMMARY:First\r\n"
        "DTSTART:20240105T090000Z\r\nDTEND:20240105T100000Z\r\nEND:VEVENT\r\nEND:VCALENDAR\r\n"
        "]]></C:calendar-data></D:prop><D:status>HTTP/1.1 200 OK</D:status></D:propstat></D:response>"
        "<D:response><D:href>/calendar/a&amp;b.ics</D:href><D:propstat><D:prop><C:calendar-data><![CDATA["
        "BEGIN:VCALENDAR\r\nBEGIN:VEVENT\r\nUID:ev2\r\nSUMMARY:Second\r\n"
        "DTSTART:20240106T090000Z\r\nDTEND:20240106T100000Z\r\nEND:VEVENT\r\nEND:VCALENDAR\r\n"
        "]]></C:calendar-data></D:prop><D:status>HTTP/1.1 200 OK</D:status></D:propstat></D:response>"
        "</D:multistatus>";

    std::vector<HttpRequest> sent;
    bool mgCompleted = false;
    bool mgOk = false;
    bool mgOnMainThread = false;
    std::vector<CalendarEvent> mgEvents;

    calendar::CalDavClient mgClient{[&](const HttpRequest& req,
                                        const calendar::CalDavClient::ResponseCallback& callback) {
      sent.push_back(req);
      if (sent.size() == 1) {
        callback(HttpResponse{.transportOk = true, .status = 207, .body = queryOmittedBody});
      } else {
        callback(HttpResponse{.transportOk = true, .status = 207, .body = multiGetBody});
      }
    }};

    mgClient.fetchEvents(
        account, utc(2024, 1, 1), utc(2024, 2, 1), true,
        [&](calendar::SyncFailure failure, std::vector<CalendarEvent> events) {
          mgOk = failure == calendar::SyncFailure::None;
          mgOnMainThread = std::this_thread::get_id() == mainThread;
          mgEvents = std::move(events);
          mgCompleted = true;
        }
    );

    ok = expect(drainUntil([&] { return mgCompleted; }), "upstream check") && ok;
    ok = expect(mgOk, "upstream check") && ok;
    ok = expect(mgOnMainThread, "upstream check") && ok;
    ok = expect(sent.size() == 2, "upstream check") && ok;
    ok = expect(sent[0].body.contains("calendar-query"), "upstream check") && ok;
    ok = expect(sent[1].method == "REPORT", "upstream check") && ok;
    ok = expect(sent[1].url == account.url, "upstream check") && ok;
    ok = expect(sent[1].allowRedirectAuth, "upstream check") && ok;
    ok = expect(sent[1].body.contains("calendar-multiget"), "upstream check") && ok;
    ok = expect(sent[1].body.contains("<D:href>/calendar/ev1.ics</D:href>"), "upstream check") && ok;
    ok = expect(sent[1].body.contains("<D:href>/calendar/a&amp;b.ics</D:href>"), "upstream check") && ok;
    ok = expect(!sent[1].body.contains("<D:href>/calendar/</D:href>"), "upstream check") && ok;
    ok = expect(!sent[1].body.contains("gone.ics"), "upstream check")
        && ok; // Duplicate href must only be requested once.
    const std::size_t firstPos = sent[1].body.find("/calendar/ev1.ics");
    ok = expect(sent[1].body.find("/calendar/ev1.ics", firstPos + 1) == std::string::npos, "upstream check") && ok;
    ok = expect(mgEvents.size() == 2, "upstream check") && ok;
  }

  // Partial inline responses keep inline calendar-data and only multiget the omitted hrefs.
  {
    const std::string partialQueryBody =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
        "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">"
        "<D:response><D:href>/calendar/inline.ics</D:href><D:propstat><D:prop><C:calendar-data><![CDATA["
        "BEGIN:VCALENDAR\r\nBEGIN:VEVENT\r\nUID:inline\r\n"
        "DTSTART:20240105T090000Z\r\nDTEND:20240105T100000Z\r\nEND:VEVENT\r\nEND:VCALENDAR\r\n"
        "]]></C:calendar-data></D:prop></D:propstat></D:response>"
        "<D:response><D:href>/calendar/deferred.ics</D:href><D:propstat><D:prop><C:calendar-data/></D:prop>"
        "<D:status>HTTP/1.1 404 Not Found</D:status></D:propstat></D:response>"
        "</D:multistatus>";
    const std::string deferredMultiGetBody =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
        "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">"
        "<D:response><D:href>/calendar/deferred.ics</D:href><D:propstat><D:prop><C:calendar-data><![CDATA["
        "BEGIN:VCALENDAR\r\nBEGIN:VEVENT\r\nUID:deferred\r\n"
        "DTSTART:20240106T090000Z\r\nDTEND:20240106T100000Z\r\nEND:VEVENT\r\nEND:VCALENDAR\r\n"
        "]]></C:calendar-data></D:prop></D:propstat></D:response>"
        "</D:multistatus>";

    std::vector<HttpRequest> sent;
    bool partialDone = false;
    std::size_t partialCount = 0;
    calendar::CalDavClient partialClient{[&](const HttpRequest& req,
                                             const calendar::CalDavClient::ResponseCallback& callback) {
      sent.push_back(req);
      callback(
          HttpResponse{
              .transportOk = true, .status = 207, .body = sent.size() == 1 ? partialQueryBody : deferredMultiGetBody
          }
      );
    }};
    partialClient.fetchEvents(
        account, utc(2024, 1, 1), utc(2024, 2, 1), false, [&](calendar::SyncFailure failure, const auto& events) {
          ok = expect(failure == calendar::SyncFailure::None, "upstream check") && ok;
          partialCount = events.size();
          partialDone = true;
        }
    );
    ok = expect(drainUntil([&] { return partialDone; }), "upstream check") && ok;
    ok = expect(sent.size() == 2, "upstream check") && ok;
    ok = expect(!sent[1].body.contains("inline.ics"), "upstream check") && ok;
    ok = expect(sent[1].body.contains("deferred.ics"), "upstream check") && ok;
    ok = expect(partialCount == 2, "upstream check") && ok;
  }

  // Large href lists are chunked across multiple calendar-multiget requests.
  {
    std::string manyQueryBody = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
                                "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">";
    for (int i = 0; i < 55; ++i) {
      manyQueryBody += "<D:response><D:href>/calendar/e";
      manyQueryBody += std::to_string(i);
      manyQueryBody += ".ics</D:href><D:propstat><D:prop><C:calendar-data/></D:prop>"
                       "<D:status>HTTP/1.1 404 Not Found</D:status></D:propstat></D:response>";
    }
    manyQueryBody += "</D:multistatus>";

    std::size_t requestCount = 0;
    bool batchDone = false;
    std::size_t batchEventCount = 0;
    calendar::CalDavClient batchClient{[&](const HttpRequest& req,
                                           const calendar::CalDavClient::ResponseCallback& callback) {
      ++requestCount;
      if (requestCount == 1) {
        callback(HttpResponse{.transportOk = true, .status = 207, .body = manyQueryBody});
        return;
      }
      std::string resp = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
                         "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">";
      std::size_t pos = 0;
      while ((pos = req.body.find("<D:href>", pos)) != std::string::npos) {
        const std::size_t endPos = req.body.find("</D:href>", pos);
        const std::string href = req.body.substr(pos + 8, endPos - (pos + 8));
        resp += "<D:response><D:href>";
        resp += href;
        resp += "</D:href><D:propstat><D:prop><C:calendar-data><![CDATA["
                "BEGIN:VCALENDAR\r\nBEGIN:VEVENT\r\nUID:";
        resp += href;
        resp += "\r\nDTSTART:20240110T090000Z\r\nDTEND:20240110T100000Z\r\nEND:VEVENT\r\nEND:VCALENDAR\r\n"
                "]]></C:calendar-data></D:prop></D:propstat></D:response>";
        pos = endPos;
      }
      resp += "</D:multistatus>";
      callback(HttpResponse{.transportOk = true, .status = 207, .body = std::move(resp)});
    }};
    batchClient.fetchEvents(
        account, utc(2024, 1, 1), utc(2024, 2, 1), false, [&](calendar::SyncFailure failure, const auto& events) {
          ok = expect(failure == calendar::SyncFailure::None, "upstream check") && ok;
          batchEventCount = events.size();
          batchDone = true;
        }
    );
    ok = expect(drainUntil([&] { return batchDone; }), "upstream check") && ok;
    ok = expect(requestCount == 3, "upstream check") && ok; // 1 calendar-query + 2 calendar-multiget batches (50 + 5)
    ok = expect(batchEventCount == 55, "upstream check") && ok;
  }

  // A failed calendar-multiget reports the failure; an unreadable or empty calendar-multiget
  // must fail the refresh (without looping) so previously cached events are preserved.
  {
    const std::string omittedOne =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
        "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">"
        "<D:response><D:href>/calendar/ev1.ics</D:href><D:propstat><D:prop><C:calendar-data/></D:prop>"
        "<D:status>HTTP/1.1 404 Not Found</D:status></D:propstat></D:response>"
        "</D:multistatus>";
    const std::string emptyMultistatus = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
                                         "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\"/>";

    std::size_t failReqs = 0;
    std::optional<calendar::SyncFailure> mgFailure;
    calendar::CalDavClient mgFailClient{[&](const HttpRequest&,
                                            const calendar::CalDavClient::ResponseCallback& callback) {
      ++failReqs;
      if (failReqs == 1) {
        callback(HttpResponse{.transportOk = true, .status = 207, .body = omittedOne});
      } else {
        callback(HttpResponse{.transportOk = true, .status = 503});
      }
    }};
    mgFailClient.fetchEvents(
        account, utc(2024, 1, 1), utc(2024, 2, 1), false, [&](calendar::SyncFailure f, const auto&) { mgFailure = f; }
    );
    ok = expect(drainUntil([&] { return mgFailure.has_value(); }), "upstream check") && ok;
    ok = expect(failReqs == 2, "upstream check") && ok;
    ok = expect(*mgFailure == calendar::SyncFailure::Server, "upstream check") && ok;
    std::size_t stillOmittedReqs = 0;
    std::optional<calendar::SyncFailure> stillOmittedFailure;
    std::size_t stillOmittedCount = 99;
    calendar::CalDavClient mgStillOmittedClient{[&](const HttpRequest&,
                                                    const calendar::CalDavClient::ResponseCallback& callback) {
      ++stillOmittedReqs;
      callback(HttpResponse{.transportOk = true, .status = 207, .body = omittedOne});
    }};
    mgStillOmittedClient.fetchEvents(
        account, utc(2024, 1, 1), utc(2024, 2, 1), false, [&](calendar::SyncFailure f, const auto& events) {
          stillOmittedFailure = f;
          stillOmittedCount = events.size();
        }
    );
    ok = expect(drainUntil([&] { return stillOmittedFailure.has_value(); }), "upstream check") && ok;
    ok = expect(stillOmittedReqs == 2, "upstream check") && ok;
    ok = expect(*stillOmittedFailure == calendar::SyncFailure::InvalidResponse, "upstream check") && ok;
    ok = expect(stillOmittedCount == 0, "upstream check") && ok;
    std::size_t droppedReqs = 0;
    std::optional<calendar::SyncFailure> droppedFailure;
    calendar::CalDavClient mgDroppedClient{[&](const HttpRequest&,
                                               const calendar::CalDavClient::ResponseCallback& callback) {
      ++droppedReqs;
      callback(
          HttpResponse{.transportOk = true, .status = 207, .body = droppedReqs == 1 ? omittedOne : emptyMultistatus}
      );
    }};
    mgDroppedClient.fetchEvents(
        account, utc(2024, 1, 1), utc(2024, 2, 1), false,
        [&](calendar::SyncFailure f, const auto&) { droppedFailure = f; }
    );
    ok = expect(drainUntil([&] { return droppedFailure.has_value(); }), "upstream check") && ok;
    ok = expect(droppedReqs == 2, "upstream check") && ok;
    ok = expect(*droppedFailure == calendar::SyncFailure::InvalidResponse, "upstream check") && ok;
  }

  // Hrefs differing only in query or in non-unreserved escapes are distinct resources; a
  // collection-level 507 truncation notice does not fail the refresh.
  {
    const auto omitted = [](std::string_view href) {
      return "<D:response><D:href>"
          + std::string(href)
          + "</D:href><D:propstat><D:prop><C:calendar-data/></D:prop>"
            "<D:status>HTTP/1.1 404 Not Found</D:status></D:propstat></D:response>";
    };
    const std::string queryBody = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
                                  "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">"
        + omitted("/calendar/event.ics?id=1")
        + omitted("/calendar/event.ics?id=2")
        + omitted("/calendar/a%2Fb.ics")
        + omitted("/calendar/a%252Fb.ics")
        + "<D:response><D:href>/calendar/</D:href><D:status>HTTP/1.1 507 Insufficient Storage</D:status>"
          "</D:response></D:multistatus>";
    const std::string firstOnly =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
        "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">"
        "<D:response><D:href>/calendar/event.ics?id=1</D:href><D:propstat><D:prop><C:calendar-data><![CDATA["
        "BEGIN:VCALENDAR\r\nBEGIN:VEVENT\r\nUID:q1\r\nSUMMARY:First\r\n"
        "DTSTART:20240105T090000Z\r\nDTEND:20240105T100000Z\r\nEND:VEVENT\r\nEND:VCALENDAR\r\n"
        "]]></C:calendar-data></D:prop><D:status>HTTP/1.1 200 OK</D:status></D:propstat></D:response>"
        "</D:multistatus>";

    std::vector<HttpRequest> sent;
    std::optional<calendar::SyncFailure> queryFailure;
    calendar::CalDavClient queryClient{[&](const HttpRequest& req,
                                           const calendar::CalDavClient::ResponseCallback& callback) {
      sent.push_back(req);
      callback(HttpResponse{.transportOk = true, .status = 207, .body = sent.size() == 1 ? queryBody : firstOnly});
    }};
    queryClient.fetchEvents(
        account, utc(2024, 1, 1), utc(2024, 2, 1), false,
        [&](calendar::SyncFailure f, const auto&) { queryFailure = f; }
    );
    ok = expect(drainUntil([&] { return queryFailure.has_value(); }), "upstream check") && ok;
    ok = expect(sent.size() == 2, "upstream check") && ok;
    ok = expect(sent[1].body.contains("<D:href>/calendar/event.ics?id=1</D:href>"), "upstream check") && ok;
    ok = expect(sent[1].body.contains("<D:href>/calendar/event.ics?id=2</D:href>"), "upstream check") && ok;
    ok = expect(sent[1].body.contains("<D:href>/calendar/a%2Fb.ics</D:href>"), "upstream check") && ok;
    ok = expect(sent[1].body.contains("<D:href>/calendar/a%252Fb.ics</D:href>"), "upstream check") && ok;
    ok = expect(*queryFailure == calendar::SyncFailure::InvalidResponse, "upstream check") && ok;
  }

  // A query-addressed resource is not the collection even when their paths match.
  {
    calendar::CalDavAccount queryAccount = account;
    queryAccount.url = "https://cal.example.com/calendar?collection=x";
    const std::string queryBody =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
        "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">"
        "<D:response><D:href>/calendar?collection=x</D:href><D:status>HTTP/1.1 507 Insufficient Storage</D:status>"
        "</D:response>"
        "<D:response><D:href>/calendar?event=1</D:href><D:propstat><D:prop><C:calendar-data/></D:prop>"
        "<D:status>HTTP/1.1 404 Not Found</D:status></D:propstat></D:response></D:multistatus>";
    std::vector<HttpRequest> sent;
    std::optional<calendar::SyncFailure> selfFailure;
    calendar::CalDavClient selfClient{[&](const HttpRequest& req,
                                          const calendar::CalDavClient::ResponseCallback& callback) {
      sent.push_back(req);
      callback(HttpResponse{.transportOk = true, .status = 207, .body = queryBody});
    }};
    selfClient.fetchEvents(
        queryAccount, utc(2024, 1, 1), utc(2024, 2, 1), false,
        [&](calendar::SyncFailure f, const auto&) { selfFailure = f; }
    );
    ok = expect(drainUntil([&] { return selfFailure.has_value(); }), "upstream check") && ok;
    ok = expect(sent.size() == 2, "upstream check") && ok;
    ok = expect(sent[1].body.contains("<D:href>/calendar?event=1</D:href>"), "upstream check") && ok;
    ok = expect(!sent[1].body.contains("collection=x"), "upstream check") && ok;
  }

  // Partial 207 failure: calendar-query returns one event inline and an href for a second,
  // then calendar-multiget returns 207 with a propstat 500 for that second event's calendar-data.
  // The refresh must fail instead of returning only the inline event and dropping the second locally.
  {
    const std::string partialQueryBody =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
        "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">"
        "<D:response><D:href>/calendar/inline.ics</D:href><D:propstat><D:prop><C:calendar-data><![CDATA["
        "BEGIN:VCALENDAR\r\nBEGIN:VEVENT\r\nUID:inline\r\n"
        "DTSTART:20240105T090000Z\r\nDTEND:20240105T100000Z\r\nEND:VEVENT\r\nEND:VCALENDAR\r\n"
        "]]></C:calendar-data></D:prop><D:status>HTTP/1.1 200 OK</D:status></D:propstat></D:response>"
        "<D:response><D:href>/calendar/broken.ics</D:href><D:propstat><D:prop><C:calendar-data/></D:prop>"
        "<D:status>HTTP/1.1 404 Not Found</D:status></D:propstat></D:response>"
        "</D:multistatus>";
    const std::string partialFailMultiGetBody =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
        "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">"
        "<D:response><D:href>/calendar/broken.ics</D:href><D:propstat><D:prop><C:calendar-data/></D:prop>"
        "<D:status>HTTP/1.1 500 Internal Server Error</D:status></D:propstat></D:response>"
        "</D:multistatus>";

    std::size_t reqs = 0;
    std::optional<calendar::SyncFailure> partialFailure;
    std::size_t partialCount = 99;
    calendar::CalDavClient partialFailClient{[&](const HttpRequest&,
                                                 const calendar::CalDavClient::ResponseCallback& callback) {
      ++reqs;
      callback(
          HttpResponse{
              .transportOk = true, .status = 207, .body = reqs == 1 ? partialQueryBody : partialFailMultiGetBody
          }
      );
    }};
    partialFailClient.fetchEvents(
        account, utc(2024, 1, 1), utc(2024, 2, 1), false, [&](calendar::SyncFailure f, const auto& events) {
          partialFailure = f;
          partialCount = events.size();
        }
    );
    ok = expect(drainUntil([&] { return partialFailure.has_value(); }), "upstream check") && ok;
    ok = expect(reqs == 2, "upstream check") && ok;
    ok = expect(*partialFailure == calendar::SyncFailure::Server, "upstream check") && ok;
    ok = expect(partialCount == 0, "upstream check") && ok;
  }

  // Genuinely empty calendars and resources confirmed deleted during calendar-multiget
  // (response-level 404 or 410) must still sync normally.
  {
    const std::string emptyCalendarBody =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
        "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">"
        "<D:response><D:href>/calendar/</D:href><D:propstat><D:prop><C:calendar-data/></D:prop>"
        "<D:status>HTTP/1.1 404 Not Found</D:status></D:propstat></D:response>"
        "</D:multistatus>";
    std::size_t emptyCalReqs = 0;
    std::optional<calendar::SyncFailure> emptyCalFailure;
    std::size_t emptyCalCount = 99;
    calendar::CalDavClient emptyCalClient{[&](const HttpRequest&,
                                              const calendar::CalDavClient::ResponseCallback& callback) {
      ++emptyCalReqs;
      callback(HttpResponse{.transportOk = true, .status = 207, .body = emptyCalendarBody});
    }};
    emptyCalClient.fetchEvents(
        account, utc(2024, 1, 1), utc(2024, 2, 1), false, [&](calendar::SyncFailure f, const auto& events) {
          emptyCalFailure = f;
          emptyCalCount = events.size();
        }
    );
    ok = expect(drainUntil([&] { return emptyCalFailure.has_value(); }), "upstream check") && ok;
    ok = expect(emptyCalReqs == 1, "upstream check") && ok;
    ok = expect(*emptyCalFailure == calendar::SyncFailure::None, "upstream check") && ok;
    ok = expect(emptyCalCount == 0, "upstream check") && ok;
    const std::string partialDeletedQueryBody =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
        "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">"
        "<D:response><D:href>/calendar/inline.ics</D:href><D:propstat><D:prop><C:calendar-data><![CDATA["
        "BEGIN:VCALENDAR\r\nBEGIN:VEVENT\r\nUID:inline\r\n"
        "DTSTART:20240105T090000Z\r\nDTEND:20240105T100000Z\r\nEND:VEVENT\r\nEND:VCALENDAR\r\n"
        "]]></C:calendar-data></D:prop><D:status>HTTP/1.1 200 OK</D:status></D:propstat></D:response>"
        "<D:response><D:href>/calendar/deleted.ics</D:href><D:propstat><D:prop><C:calendar-data/></D:prop>"
        "<D:status>HTTP/1.1 404 Not Found</D:status></D:propstat></D:response>"
        "</D:multistatus>";
    const std::string deleted404MultiGetBody =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
        "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">"
        "<D:response><D:href>/calendar/deleted.ics</D:href><D:status>HTTP/1.1 404 Not Found</D:status></D:response>"
        "</D:multistatus>";
    std::size_t delReqs = 0;
    std::optional<calendar::SyncFailure> delFailure;
    std::size_t delCount = 99;
    calendar::CalDavClient delClient{[&](const HttpRequest&, const calendar::CalDavClient::ResponseCallback& callback) {
      ++delReqs;
      callback(
          HttpResponse{
              .transportOk = true,
              .status = 207,
              .body = delReqs == 1 ? partialDeletedQueryBody : deleted404MultiGetBody
          }
      );
    }};
    delClient.fetchEvents(
        account, utc(2024, 1, 1), utc(2024, 2, 1), false, [&](calendar::SyncFailure f, const auto& events) {
          delFailure = f;
          delCount = events.size();
        }
    );
    ok = expect(drainUntil([&] { return delFailure.has_value(); }), "upstream check") && ok;
    ok = expect(delReqs == 2, "upstream check") && ok;
    ok = expect(*delFailure == calendar::SyncFailure::None, "upstream check") && ok;
    ok = expect(delCount == 1, "upstream check") && ok;
    const std::string onlyDeletedQueryBody =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
        "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">"
        "<D:response><D:href>/calendar/gone.ics</D:href><D:propstat><D:prop><C:calendar-data/></D:prop>"
        "<D:status>HTTP/1.1 404 Not Found</D:status></D:propstat></D:response>"
        "</D:multistatus>";
    const std::string deleted410MultiGetBody =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
        "<D:multistatus xmlns:D=\"DAV:\" xmlns:C=\"urn:ietf:params:xml:ns:caldav\">"
        "<D:response><D:href>/calendar/gone.ics</D:href><D:status>HTTP/1.1 410 Gone</D:status></D:response>"
        "</D:multistatus>";
    std::size_t goneReqs = 0;
    std::optional<calendar::SyncFailure> goneFailure;
    std::size_t goneCount = 99;
    calendar::CalDavClient goneClient{[&](const HttpRequest&,
                                          const calendar::CalDavClient::ResponseCallback& callback) {
      ++goneReqs;
      callback(
          HttpResponse{
              .transportOk = true, .status = 207, .body = goneReqs == 1 ? onlyDeletedQueryBody : deleted410MultiGetBody
          }
      );
    }};
    goneClient.fetchEvents(
        account, utc(2024, 1, 1), utc(2024, 2, 1), false, [&](calendar::SyncFailure f, const auto& events) {
          goneFailure = f;
          goneCount = events.size();
        }
    );
    ok = expect(drainUntil([&] { return goneFailure.has_value(); }), "upstream check") && ok;
    ok = expect(goneReqs == 2, "upstream check") && ok;
    ok = expect(*goneFailure == calendar::SyncFailure::None, "upstream check") && ok;
    ok = expect(goneCount == 0, "upstream check") && ok;
  }

  return ok ? 0 : 1;
}
