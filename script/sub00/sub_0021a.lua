if CheckGameFlag(595) == true and CheckGameFlag(684) == false then
  ChangeScript("/script/sub00/sub_0021p.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 21 then
  ChangeScript("/script/sub00/sub_0021d.lbn")
  return
elseif CheckGameFlag(596) == true and CheckGameFlag(594) == false and CheckGameFlag(595) == false and (GetJobLevel(0) < 40 and GetJob(0) == 2 or GetJob(0) ~= 2 and GetJob(0) ~= 9) then
  ChangeScript("/script/sub00/sub_0021b.lbn")
  return
elseif CheckGameFlag(593) == true and CheckGameFlag(594) == false and CheckGameFlag(595) == false and (GetJobLevel(0) < 40 and GetJob(0) == 2 or GetJob(0) ~= 2 and GetJob(0) ~= 9) then
  ChangeScript("/script/sub00/sub_0021b.lbn")
  return
elseif CheckGameFlag(594) == true and CheckGameFlag(595) == false and (GetJobLevel(0) < 40 and GetJob(0) == 2 or GetJob(0) ~= 2 and GetJob(0) ~= 9) then
  ChangeScript("/script/sub00/sub_0021d.lbn")
  return
elseif CheckGameFlag(599) == true then
  ChangeScript("/script/sub00/sub_0021c.lbn")
  return
elseif CheckGameFlag(593) == true then
  ChangeScript("/script/sub00/sub_0021d.lbn")
  return
elseif GetGameProgress() >= 700 and CheckGameFlag(593) == false and (GetJobLevel(0) >= 40 and GetJob(0) == 2 or GetJob(0) == 9) then
  ChangeScript("/script/sub00/sub_0021e.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0021b.lbn")
  return
end
