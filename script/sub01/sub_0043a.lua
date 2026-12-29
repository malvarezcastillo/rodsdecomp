if CheckGameFlag(816) == true then
  ChangeScript("/script/sub01/sub_0043b.lbn")
  return
elseif CheckGameFlag(816) == false and GetQuestID() ~= -1 and GetQuestID() ~= 43 then
  ChangeScript("/script/sub01/sub_0043d.lbn")
  return
elseif CheckGameFlag(817) == true and CheckGameFlag(815) == false and CheckGameFlag(816) == false and GetJobLevel(0) < 20 and GetJob(0) ~= 3 and GetJob(0) ~= 10 then
  ChangeScript("/script/sub01/sub_0043f.lbn")
  return
elseif CheckGameFlag(814) == true and CheckGameFlag(815) == false and CheckGameFlag(816) == false and GetJobLevel(0) < 20 and GetJob(0) ~= 3 and GetJob(0) ~= 10 then
  ChangeScript("/script/sub01/sub_0043f.lbn")
  return
elseif CheckGameFlag(815) == true and CheckGameFlag(816) == false and GetJobLevel(0) < 20 and GetJob(0) ~= 3 and GetJob(0) ~= 10 then
  ChangeScript("/script/sub01/sub_0043d.lbn")
  return
elseif CheckGameFlag(815) == true and CheckGameFlag(816) == false and CheckGameFlag(818) == true then
  ChangeScript("/script/sub01/sub_0043c.lbn")
  return
elseif CheckGameFlag(814) == true and CheckGameFlag(816) == false then
  ChangeScript("/script/sub01/sub_0043d.lbn")
  return
elseif GetGameProgress() >= 500 and CheckGameFlag(816) == false and (GetJobLevel(0) >= 20 and GetJob(0) == 3 or GetJob(0) == 10) then
  ChangeScript("/script/sub01/sub_0043e.lbn")
  return
else
  ChangeScript("/script/sub01/sub_0043f.lbn")
  return
end
