if CheckGameFlag(1588) == true and CheckGameFlag(691) == false then
  ChangeScript("/script/sub03/sub_0077p.lbn")
  return
elseif CheckGameFlag(1586) == true and GetQuestID() ~= -1 and GetQuestID() ~= 77 then
  ChangeScript("/script/sub03/sub_0077d.lbn")
  return
elseif CheckGameFlag(1589) == true and CheckGameFlag(1587) == false and CheckGameFlag(1588) == false and (GetJobLevel(0) < 40 and GetJob(0) == 1 or GetJob(0) ~= 1 and GetJob(0) ~= 8) then
  ChangeScript("/script/sub03/sub_0077b.lbn")
  return
elseif CheckGameFlag(1586) == true and CheckGameFlag(1587) == false and CheckGameFlag(1588) == false and (GetJobLevel(0) < 40 and GetJob(0) == 1 or GetJob(0) ~= 1 and GetJob(0) ~= 8) then
  ChangeScript("/script/sub03/sub_0077b.lbn")
  return
elseif CheckGameFlag(1587) == true and CheckGameFlag(1588) == false and (GetJobLevel(0) < 40 and GetJob(0) == 1 or GetJob(0) ~= 1 and GetJob(0) ~= 8) then
  ChangeScript("/script/sub03/sub_0077d.lbn")
  return
elseif CheckGameFlag(1587) == true and CheckGameFlag(1588) == false and GetItemNum(1, 15) >= 20 then
  SubItem(1, 15, 20)
  ChangeScript("/script/sub03/sub_0077c.lbn")
  return
elseif CheckGameFlag(1586) == true then
  ChangeScript("/script/sub03/sub_0077d.lbn")
  return
elseif GetGameProgress() >= 700 and CheckGameFlag(1586) == false and GetQuestID() == -1 and (GetJobLevel(0) >= 40 and GetJob(0) == 1 or GetJob(0) == 8) then
  ChangeScript("/script/sub03/sub_0077e.lbn")
  return
else
  ChangeScript("/script/sub03/sub_0077b.lbn")
  return
end
