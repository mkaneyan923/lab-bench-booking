// Merge inside match /databases/{database}/documents in the current rules BEFORE publishing tokyo-setup.
// Requires approved(), isAdmin(), currentOrFuture(data) and dayKey(t). This is NOT a standalone ruleset.
    // One shared incubator cleaning per JST day. No booking privileges are changed.
    match /v2Cleanings/{id} {
      function validCleaning() {
        let c = request.resource.data;
        return c.keys().hasOnly(['dayKey','dayStart','start','end','name','note','ownerUid','updatedAt'])
          && c.dayStart is timestamp && c.dayKey is int
          && c.dayKey == dayKey(c.dayStart) && id == string(c.dayKey)
          && currentOrFuture(c)
          && c.start is int && c.end is int && c.start >= 480 && c.end <= 1140
          && c.start < c.end && c.start % 30 == 0 && c.end % 30 == 0
          && c.name is string && c.name.size() > 0 && c.name.size() <= 30
          && c.note is string && c.note.size() <= 120 && c.updatedAt == request.time;
      }
      function editor() {
        return approved() && (resource.data.ownerUid == request.auth.uid || isAdmin());
      }
      allow get: if approved() && (resource == null || currentOrFuture(resource.data));
      allow list: if approved() && currentOrFuture(resource.data);
      allow create: if approved() && request.resource.data.ownerUid == request.auth.uid && validCleaning();
      allow update: if editor() && validCleaning()
        && request.resource.data.ownerUid == resource.data.ownerUid && request.resource.data.name == resource.data.name;
      allow delete: if editor() && currentOrFuture(resource.data);
    }
