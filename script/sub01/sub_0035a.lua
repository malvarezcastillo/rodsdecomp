if CheckGameFlag(742) == true and CheckGameFlag(689) == false then
  ChangeScript("/script/sub01/sub_0035p.lbn")
  return
elseif CheckGameFlag(742) == true then
  ChangeScript("/script/sub01/sub_0035b.lbn")
  return
elseif CheckGameFlag(743) == true and CheckGameFlag(744) == true and CheckGameFlag(745) == true then
  ChangeScript("/script/sub01/sub_0035c.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 35 or CheckGameFlag(740) == true then
  ChangeScript("/script/sub01/sub_0035d.lbn")
  return
elseif GetGameProgress() >= 304 and GetQuestID() == -1 and CheckGameFlag(740) == false then
  ChangeScript("/script/sub01/sub_0035e.lbn")
  return
else
  ChangeScript("/script/sub01/sub_0035f.lbn")
  return
end
