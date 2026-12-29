if CheckGameFlag(1608) == true and CheckGameFlag(692) == false then
  ChangeScript("/script/sub03/sub_0080p.lbn")
  return
elseif CheckGameFlag(1606) == true and GetQuestID() ~= -1 and GetQuestID() ~= 80 then
  ChangeScript("/script/sub03/sub_0080d.lbn")
  return
elseif CheckGameFlag(1609) == true and CheckGameFlag(1607) == false and CheckGameFlag(1608) == false and (GetJobLevel(0) < 40 and GetJob(0) == 4 or GetJob(0) ~= 4 and GetJob(0) ~= 11) then
  ChangeScript("/script/sub03/sub_0080b.lbn")
  return
elseif CheckGameFlag(1606) == true and CheckGameFlag(1607) == false and CheckGameFlag(1608) == false and (GetJobLevel(0) < 40 and GetJob(0) == 4 or GetJob(0) ~= 4 and GetJob(0) ~= 11) then
  ChangeScript("/script/sub03/sub_0080b.lbn")
  return
elseif CheckGameFlag(1607) == true and CheckGameFlag(1608) == false and (GetJobLevel(0) < 40 and GetJob(0) == 4 or GetJob(0) ~= 4 and GetJob(0) ~= 11) then
  ChangeScript("/script/sub03/sub_0080d.lbn")
  return
elseif CheckGameFlag(1610) == true and CheckGameFlag(1607) == true then
  ChangeScript("/script/sub03/sub_0080c.lbn")
  return
elseif CheckGameFlag(1606) == true then
  ChangeScript("/script/sub03/sub_0080d.lbn")
  return
elseif GetGameProgress() >= 700 and CheckGameFlag(1606) == false and GetQuestID() == -1 and (GetJobLevel(0) >= 40 and GetJob(0) == 4 or GetJob(0) == 11) then
  ChangeScript("/script/sub03/sub_0080e.lbn")
  return
else
  ChangeScript("/script/sub03/sub_0080b.lbn")
  return
end
