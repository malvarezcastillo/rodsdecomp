if GetJob(0) == 3 then
  ChangeScript("/script/guild/gld_jobchg_hun.lbn")
  return
elseif GetJob(0) == 10 then
  ChangeScript("/script/guild/gld_limit_hun.lbn")
  return
else
  ChangeScript("/script/guild/gld_jobchg_arc.lbn")
  return
end
