// Merge under /databases/{database}/documents before publishing this UI. Requires approved().
    // Client can only enqueue the actual scheduling change in the same atomic write.
    match /v2CleaningEvents/{id} {
      function slotMatches(slot, data) {
        return slot == {'day': data.dayKey, 'start': data.start, 'end': data.end};
      }
      function cleanPath(slot) {
        let key = string(slot.day);
        return /databases/$(database)/documents/v2Cleanings/$(key);
      }
      function actualChange(a,b) {
        let sameDate = a != null && b != null && a.day == b.day;
        return a != b
          && (a == null || (slotMatches(a,get(cleanPath(a)).data)
              && (sameDate || !existsAfter(cleanPath(a)))))
          && (b == null || ((sameDate || !exists(cleanPath(b)))
              && slotMatches(b,getAfter(cleanPath(b)).data)
              && getAfter(cleanPath(b)).data.updatedAt == request.time));
      }
      allow create: if approved() && id.matches('^[a-zA-Z0-9]{20}$')
        && request.resource.data.keys().hasOnly(['before','after','createdAt','pending'])
        && request.resource.data.createdAt == request.time && request.resource.data.pending == true
        && actualChange(request.resource.data.before, request.resource.data.after);
      allow read, update, delete: if false;
    }
