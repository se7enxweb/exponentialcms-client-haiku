/*
 * ExpReader: a tiny native Haiku reader of an Exponential installation. It lists the children of a location (by
 * default the content root, location 2) in a window, read through the content REST API with Exponential::Client.
 *
 *     ExpReader [site] [location-id]        (default: https://doc.exponential.earth 2)
 *
 * SPDX-License-Identifier: MIT OR LGPL-2.1-or-later OR GPL-2.0-or-later
 */

#include <stdlib.h>

#include <Application.h>
#include <LayoutBuilder.h>
#include <ListView.h>
#include <ScrollView.h>
#include <String.h>
#include <StringView.h>
#include <Window.h>

#include <ExpClient.h>

static const char* kSignature = "application/x-vnd.exponentialcms-reader";
static const uint32 kMsgPage = 'eprg';


struct Request {
	BString site;
	int64 location;
	BMessenger window;
};


/* Runs in its own thread: the client blocks until the answer is read, the window's loop must not. */
static status_t
ReadChildren(void* data)
{
	Request* request = static_cast<Request*>(data);
	Exponential::Client client(request->site.String());
	Exponential::ContentPage page;
	Exponential::ListChildrenQuery query;
	query.limit = 50;

	BMessage reply(kMsgPage);
	if (client.ListChildren(request->location, page, query) == B_OK) {
		for (const auto& item : page.items) {
			BString line(item->name ? item->name->String() : "(no name)");
			if (item->className)
				line << "  (" << *item->className << ")";
			reply.AddString("line", line);
		}
		BString status;
		status << (int32)page.items.size() << " of " << page.total.value_or((int64)page.items.size())
			<< " children, schema " << client.ServedSchemaHash();
		if (client.ServedSchemaHash() != Exponential::SCHEMA_HASH)
			status << " (the client knows " << Exponential::SCHEMA_HASH << ")";
		reply.AddString("status", status);
	} else {
		BString status("Could not read the children: ");
		status << client.LastError();
		reply.AddString("status", status);
	}
	request->window.SendMessage(&reply);
	delete request;
	return B_OK;
}


class ReaderWindow : public BWindow {
public:
	ReaderWindow(const BString& site, int64 location)
		:
		BWindow(BRect(100, 100, 620, 520), "Exponential reader", B_TITLED_WINDOW,
			B_AUTO_UPDATE_SIZE_LIMITS | B_QUIT_ON_WINDOW_CLOSE)
	{
		fList = new BListView("children");
		fStatus = new BStringView("status", "Reading…");
		BString title;
		title << site << ", location " << location;
		BLayoutBuilder::Group<>(this, B_VERTICAL, B_USE_DEFAULT_SPACING)
			.SetInsets(B_USE_WINDOW_INSETS)
			.Add(new BStringView("site", title.String()))
			.Add(new BScrollView("scroll", fList, 0, false, true))
			.Add(fStatus);

		Request* request = new Request{site, location, BMessenger(this)};
		thread_id thread = spawn_thread(ReadChildren, "exp reader", B_NORMAL_PRIORITY, request);
		if (thread < B_OK || resume_thread(thread) != B_OK) {
			delete request;
			fStatus->SetText("Could not start the reader thread.");
		}
	}

	void MessageReceived(BMessage* message) override
	{
		if (message->what != kMsgPage) {
			BWindow::MessageReceived(message);
			return;
		}
		BString line;
		for (int32 i = 0; message->FindString("line", i, &line) == B_OK; i++)
			fList->AddItem(new BStringItem(line.String()));
		BString status;
		if (message->FindString("status", &status) == B_OK)
			fStatus->SetText(status.String());
	}

private:
	BListView* fList;
	BStringView* fStatus;
};


class ReaderApp : public BApplication {
public:
	ReaderApp(const BString& site, int64 location)
		:
		BApplication(kSignature),
		fSite(site),
		fLocation(location)
	{
	}

	void ReadyToRun() override
	{
		(new ReaderWindow(fSite, fLocation))->Show();
	}

private:
	BString fSite;
	int64 fLocation;
};


int
main(int argc, char** argv)
{
	BString site(argc > 1 ? argv[1] : "https://doc.exponential.earth");
	int64 location = argc > 2 ? strtoll(argv[2], NULL, 10) : 2;
	ReaderApp app(site, location);
	app.Run();
	return 0;
}
