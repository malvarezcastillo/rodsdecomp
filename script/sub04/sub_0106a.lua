if CheckGameFlag(654) == true and CheckGameFlag(695) == false then
  ChangeScript("/script/sub04/sub_0106p.lbn")
  return
elseif CheckGameFlag(654) == true then
  ChangeScript("/script/sub04/sub_0106b.lbn")
  return
elseif CheckGameFlag(656) == true then
  ChangeScript("/script/sub04/sub_0106c.lbn")
  return
elseif CheckGameFlag(652) == true then
  ChangeScript("/script/sub04/sub_0106d.lbn")
  return
elseif CheckGameFlag(652) == false and GetQuestID() == -1 then
  ChangeScript("/script/sub04/sub_0106e.lbn")
  return
else
  ChangeScript("/script/sub04/sub_0106f.lbn")
  return
end
